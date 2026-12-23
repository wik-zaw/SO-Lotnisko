#include "common_ipc.h"
#include "common_czas.h"
#include "common_log.h"

//wysylanie zadanie do wiezy i czekanie na odpowiedz dla zadanego PID
static int zadaj(const ipc_t *ipc,int akcja, int typ){
    komunikat_t m = { .mtype = ZAD_PLANOWO, .pid = getpid(), .akcja = akcja, .dane = typ };
    if (wyslij_msg(ipc->msg_wieza,&m)==-1) return -1;
    komunikat_t odp;
    return odbierz_msg(ipc->msg_odp,&odp, (long)getpid());
}

/*
przebieg lotu:
 *   log "prosi o lądowanie" -> żądanie lądowania -> log "wylądował"
 *   turnaround
 *   log "prosi o start" -> żądanie startu -> log "wystartował"
 * Zwraca 0 gdy OK, -1 przy błędzie
 */
static int przebieg_lotu(const ipc_t *ipc, stan_lotniska_t *stan, int fd, int numer, int typ)
{
    const char *nazwa = (typ == SZEROKOKADLUBOWY) ? "szerokokadlubowy" : "waskokadlubowy";

    zapisz_log(fd, "[t=%.1f min] samolot #%d (%s) prosi o ladowanie",
               czas_sym_min(stan), numer, nazwa);
    if (zadaj(ipc, AK_LADOWANIE, typ) == -1) return -1;
    zapisz_log(fd, "[t=%.1f min] samolot #%d wyladowal", czas_sym_min(stan), numer);

    czekaj_min(stan, TURNAROUND_MIN);       /* atrapa obslugi naziemnej */

    zapisz_log(fd, "[t=%.1f min] samolot #%d prosi o start", czas_sym_min(stan), numer);
    if (zadaj(ipc, AK_START, typ) == -1) return -1;
    zapisz_log(fd, "[t=%.1f min] samolot #%d wystartowal", czas_sym_min(stan), numer);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "Uzycie: %s <numer> <typ 0|1>\n", argv[0]);
        return EXIT_FAILURE;
    }
    int numer = atoi(argv[1]);
    int typ   = atoi(argv[2]);

    ipc_t ipc;
    if (otworz_ipc(&ipc) != 0) return EXIT_FAILURE;

    stan_lotniska_t *stan = dolacz_pam(ipc.shm_id);
    int fd = otworz_log();
    int kod = EXIT_FAILURE;

    if (stan != NULL && fd != -1 && przebieg_lotu(&ipc, stan, fd, numer, typ) == 0)
        kod = EXIT_SUCCESS;

    //sprzatanie
    if (fd != -1) close(fd);
    if (stan != NULL) shmdt(stan);
    sem_v(ipc.sem_id, SEM_PULA);            //oddaj miejsce w puli samolotow 
    return kod;
}