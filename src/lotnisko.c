//pierwsze testowe

#include "common_validacja.h"
#include "common_ipc.h"
#include "common_log.h"
#include <sys/wait.h>

int main(int argc, char **argv)
{
    konfiguracja_t kfg;
    ipc_t ipc;

    if (wczytaj_konfiguracje(argc, argv, &kfg) != 0)
        return EXIT_FAILURE;

    printf("Konfiguracja OK: samoloty=%d, rownolegle=%d, skala=%d\n",
           kfg.l_samolotow, kfg.l_rownolegle, kfg.skala_cz);
    
    if (utworz_ipc(&ipc, kfg.l_rownolegle)!=0) {
        sprzataj(&ipc);
        return EXIT_FAILURE;
    }
    printf("IPC utworzone: shm=%d sem=%d msg_wieza=%d msg_odp=%d\n",
           ipc.shm_id, ipc.sem_id, ipc.msg_wieza, ipc.msg_odp);
    
    

    stan_lotniska_t *stan = dolacz_pam(ipc.shm_id);
    if (stan !=NULL){
        stan->stan_pasa = PAS_WOLNY;
        printf("Pamiec dzielona dziala, pas wolny.\n");
        shmdt(stan);
    }


    //printf("Sprawdz w drugim terminalu: ipcs -a   (masz 10 s)\n");

    pid_t lg=fork();
    if (lg==-1) BLAD_FATALNY("fork(logger)");
    if (lg==0){
        execl("./bin/logger","logger",(char*)NULL);
        BLAD_FATALNY("execl(logger)");
    }
    sleep(1);

    for (int i=0; i<3;i++){
        pid_t p=fork();
        if (p==-1){ BLAD_FATALNY("fork()");}
        if (p==0){
            int fd= otworz_log();
            if (fd==-1) exit(EXIT_FAILURE);
            for (int j=0;j<5;j++){
                zapisz_log(fd,"proces testowy %d, linia %d",i,j);
            }
            close(fd);
            exit(EXIT_SUCCESS);
        }
    }
    for (int i = 0; i < 3; i++) {
    if (wait(NULL) == -1) BLAD_SYS("wait");
    }

    int fd=otworz_log();
    zapisz_log(fd,"KONIEC_LOGU");
    close(fd);
    waitpid(lg,NULL,0);


    //sleep(10);

    sprzataj(&ipc);
    printf("IPC usuniete.\n");

    return EXIT_SUCCESS;
}