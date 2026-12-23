#include "common_ipc.h"
#include "common_log.h"
#include "common_czas.h"

static void zmien_stan_pasa(const ipc_t *ipc, stan_lotniska_t *stan,
    stan_pasa_t nowy, int licz_ladowanie, int licz_start){
        sem_p(ipc->sem_id,SEM_MUTEX_SHM);
        stan->stan_pasa=nowy;
        stan->licznik_ladowan+= licz_ladowanie;
        stan->licznik_start+=licz_start;
        sem_v(ipc->sem_id,SEM_MUTEX_SHM);
    }



/*
 Pseudokod- pętla:
  msgrcv(żądanie, typ = -ZAD_KONIEC)   <- najwyższy priorytet pierwszy, blokuje
 jeśli AKCJA_KONIEC -> koniec
   pas := zajęty (lądowanie/start); czekaj ODSTEP_PASA_MIN; pas := wolny
    msgsnd(odpowiedź, mtype = PID samolotu)
 */

 int main(void){
    ipc_t ipc;
    if (otworz_ipc(&ipc)!=0) return EXIT_FAILURE;
    stan_lotniska_t *stan= dolacz_pam(ipc.shm_id);
    if (stan==NULL) return EXIT_FAILURE;
    int fd = otworz_log();
    if (fd==-1) return EXIT_FAILURE;

    zapisz_log(fd,"Kontroler:start");
    for(;;){
        komunikat_t m;
        if (odbierz_msg(ipc.msg_wieza,&m,-(long)ZAD_KONIEC)==-1) break;
        if (m.akcja==AK_KONIEC) break;

        int ladowanie=(m.akcja==AK_LADOWANIE);
        zmien_stan_pasa(&ipc,stan, ladowanie ? PAS_LADOWANIE : PAS_START,0,0);
        zapisz_log(fd, "[t=%.1f min] pas zajety: %s samolotu %d",
                   czas_sym_min(stan), ladowanie ? "ladowanie" : "start", (int)m.pid);
        
        czekaj_min(stan, ODSTEP_PASA_MIN);

        zmien_stan_pasa(&ipc,stan,PAS_WOLNY,ladowanie,!ladowanie);
        zapisz_log(fd, "[t=%.1f min] pas wolny po: %s samolotu %d",
                   czas_sym_min(stan), ladowanie ? "ladowanie" : "start", (int)m.pid);
        
        komunikat_t odp= {.mtype=(long)m.pid,.pid=getpid(),.akcja=m.akcja,.dane=0};
        if (wyslij_msg(ipc.msg_odp,&odp)==-1) break;

    }

    zapisz_log(fd,"Kontroler:koniec");
    close(fd);
    shmdt(stan);
    return EXIT_SUCCESS;
 }
