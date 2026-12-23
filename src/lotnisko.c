//pierwsze testowe

#include "common_validacja.h"
#include "common_ipc.h"
#include "common_log.h"
#include "common_czas.h"
#include <sys/wait.h>
#include <sys/stat.h>

//fork plus exec programu
static pid_t uruchom(char *const argv[]){
    pid_t p=fork();
    if (p==-1 ) {BLAD_SYS("fork"); return -1;}
    if (p==0){
        execv(argv[0],argv);
        perror(argv[0]);
        exit(127);
    }
    return p;
}

//czekanie na konkretny proces
static void czekaj_na(pid_t p, const char *nazwa){
    int status;
    while (waitpid(p,&status,0)==-1){
        if (errno=EINTR) continue;
        BLAD_SYS("waitpid");
        return;
    }
    if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
        fprintf(stderr, "UWAGA: %s zakonczyl sie kodem %d\n", nazwa, WEXITSTATUS(status));
}

/*
 Pseudokod:
 walidacja -> IPC -> stan poczatkowy w pam. dzielonej
 mkfifo; uruchom logger; otworzenie log
 uruchom kontroler, generator
 czekaj na generator 
 wyslij kontrolerowi KONIEC, czekaj na kontroler
 wyslij loggerowi KONIEC_LOGU, czekaj na logger
 wypisz statystyki, odlaczenie pamieci, usuniecie IPC
 */


int main(int argc, char **argv)
{
    konfiguracja_t kfg;
    ipc_t ipc;

    if (wczytaj_konfiguracje(argc, argv, &kfg) != 0)
        return EXIT_FAILURE;

    //printf("Konfiguracja OK: samoloty=%d, rownolegle=%d, skala=%d\n",
    //     kfg.l_samolotow, kfg.l_rownolegle, kfg.skala_cz);
    
    if (utworz_ipc(&ipc, kfg.l_rownolegle)!=0) {
        sprzataj(&ipc);
        return EXIT_FAILURE;
    }
    //printf("IPC utworzone: shm=%d sem=%d msg_wieza=%d msg_odp=%d\n",
      //     ipc.shm_id, ipc.sem_id, ipc.msg_wieza, ipc.msg_odp);
    
    

    stan_lotniska_t *stan = dolacz_pam(ipc.shm_id);
    if (stan ==NULL){ sprzataj(&ipc); return EXIT_FAILURE;}
    memset(stan,0,sizeof *stan);
    stan->stan_pasa=PAS_WOLNY;
    stan->lotnisko_otwarte=1;
    stan->skala_cz=kfg.skala_cz;
    stan->czas_start=czas_teraz();


    if (mkfifo(SCIEZKA_LOG, IPC_PRAWA) == -1 && errno != EEXIST) {
        BLAD_SYS("mkfifo");
        shmdt(stan); sprzataj(&ipc);
        return EXIT_FAILURE;
    }


    char *arg_logger[]={"./bin/logger",NULL};
    char *arg_kontroler[]= {"./bin/kontroler",NULL};
    char snum[16];
    snprintf(snum, sizeof snum,"%d",kfg.l_samolotow);
    char *arg_generator[]= {"./bin/generator",snum,NULL};


    pid_t logger=uruchom(arg_logger);
    int fd=otworz_log();

    if (logger == -1 || fd == -1) {
        if (logger > 0) kill(logger, SIGTERM);
        shmdt(stan); sprzataj(&ipc); unlink(SCIEZKA_LOG);
        return EXIT_FAILURE;
    }

    zapisz_log(fd, "launcher: start, samoloty=%d rownolegle=%d skala=%d",
               kfg.l_samolotow, kfg.l_rownolegle, kfg.skala_cz);

    pid_t kontroler = uruchom(arg_kontroler);
    pid_t generator = uruchom(arg_generator);

    if (generator > 0) czekaj_na(generator, "generator");

    komunikat_t koniec = { .mtype = ZAD_KONIEC, .pid = getpid(), .akcja = AK_KONIEC, .dane = 0 };
    wyslij_msg(ipc.msg_wieza, &koniec);
    if (kontroler > 0) czekaj_na(kontroler, "kontroler");

    zapisz_log(fd, "launcher: ladowan=%ld startow=%ld przekierowan=%ld",
               stan->licznik_ladowan, stan->licznik_start, stan->licznik_przekierowan);
    zapisz_log(fd,"KONIEC_LOGU");
    close(fd);
    //waitpid(lg,NULL,0);
    czekaj_na(logger,"logger");

    printf("Symulacja zakonczona: ladowan=%ld, startow=%ld\n",
           stan->licznik_ladowan, stan->licznik_start);
    shmdt(stan);


    //sleep(10);

    sprzataj(&ipc);
    printf("IPC usuniete.\n");

    return EXIT_SUCCESS;
}