#include "common_ipc.h"
#include "common_czas.h"
#include <signal.h>
#include <sys/wait.h>

//zbiera wszystkie zakonczone samoloty
static void obluz_sigchld(int sig){
    (void)sig;
    int zapis=errno;
    while (waitpid(-1,NULL,WNOHANG)>0){}
    errno=zapis;
}

/*
 Pseudokod
 sem_p(PULA) <- blokuje, gdy jest juz maksymlana liczba samolotów naraz
 odczekaj losowy odstep (minuty symulacji)
fork + exec samolot i typ
 jesli fork sie nie udał to oddaj miejsce, chwila przerwy, ponow
poczekaj na wszystkie samoloty
 */

 int main(int argc, char **argv){
    if (argc != 2) { fprintf(stderr, "Uzycie: %s <liczba samolotow>\n", argv[0]); return EXIT_FAILURE; }
    int n=atoi(argv[1]);

    ipc_t ipc;
    if (otworz_ipc(&ipc)!=0) return EXIT_FAILURE;
    stan_lotniska_t *stan=dolacz_pam(ipc.shm_id);
    if (stan==NULL) return EXIT_FAILURE;

    struct sigaction sa;
    memset(&sa,0,sizeof sa);
    sa.sa_handler=obluz_sigchld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags=SA_RESTART | SA_NOCLDSTOP;
    if (sigaction(SIGCHLD,&sa,NULL)==-1) BLAD_FATALNY("sigacaction(SIGCHLD)");


    srand((unsigned)getpid());
    for (int i=1;i<=n;i++){
        if (sem_p(ipc.sem_id,SEM_PULA)==-1) break;
        czekaj_min(stan, rand() %4);

        char snum[16];
        char styp[4];
        snprintf(snum,sizeof snum,"%d",i);
        snprintf(styp, sizeof styp, "%d", (rand() % 100 < 20) ? SZEROKOKADLUBOWY : WASKOKADLUBOWY);

        pid_t p;
        while ((p = fork()) == -1 && errno == EAGAIN) {
            BLAD_SYS("fork(samolot)");
            struct timespec t= {0,100*1000*1000};
            nanosleep(&t,NULL);
        }

        if (p==-1){
            BLAD_SYS("fork(samolot)");
            sem_v(ipc.sem_id,SEM_PULA); break;
        }
        if (p==0){
            execl("./bin/samolot","samolot",snum,styp, (char*)NULL);
            perror("execl(samolot)");
            exit(EXIT_FAILURE);
        }
    }

    for(;;){
        if (wait(NULL)==-1){
            if (errno==EINTR)continue;
            break;
        }
    }
    shmdt(stan);
    return EXIT_SUCCESS;


    
 }