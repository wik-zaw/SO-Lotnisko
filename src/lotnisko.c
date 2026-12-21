//pierwsze testowe

#include "common_validacja.h"
#include "common_ipc.h"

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


    printf("Sprawdz w drugim terminalu: ipcs -a   (masz 10 s)\n");
    sleep(10);

    sprzataj(&ipc);
    printf("IPC usuniete.\n");

    return EXIT_SUCCESS;
}