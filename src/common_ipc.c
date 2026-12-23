#include "common_ipc.h"

// dla semctl
union semun{
    int val;
    struct semid_ds *buf;
    unsigned short *array;

};

key_t klucz(int id)
{
    key_t k = ftok(IPC_SCIEZKA, id);
    if (k == -1)
        BLAD_SYS("ftok");
    return k;
}

int utworz_ipc(ipc_t *ipc, int pula_samolotow){
    key_t kl;

    ipc->shm_id = ipc->sem_id = ipc->msg_wieza = ipc->msg_odp = -1;
    
    //pamiec dzielona
    if ((kl=klucz(ID_SHM))== -1){
        return -1;
    }
    ipc->shm_id = shmget(kl, sizeof(stan_lotniska_t), IPC_CREAT | IPC_EXCL | IPC_PRAWA);
    if (ipc->shm_id == -1) { BLAD_SYS("shmget"); return -1; }

    //semafory
    if ((kl=klucz(ID_SEM))== -1) return -1;
    ipc->sem_id=semget(kl,LICZBA_SEM,IPC_CREAT | IPC_EXCL| IPC_PRAWA);
    if (ipc->sem_id==-1) {BLAD_SYS("semget"); return -1;}

    union semun arg;
    unsigned short wartosci[LICZBA_SEM];
    wartosci[SEM_MUTEX_SHM]=1;   //mutex wolny
    wartosci[SEM_PAS]=1;   //pas wolny
    wartosci[SEM_STANOWISKA]= MAX_STANOWISK;
    wartosci[SEM_PULA]= (unsigned short)pula_samolotow;
    arg.array=wartosci;
     if (semctl(ipc->sem_id, 0, SETALL, arg) == -1) {
        BLAD_SYS("semctl(SETALL)");
        return -1;
    }

    //kolejki
    if ((kl=klucz(ID_MSG_WIEZA))==-1) return -1;
    ipc->msg_wieza=msgget(kl,IPC_CREAT | IPC_EXCL| IPC_PRAWA);
    if (ipc->msg_wieza==-1) {BLAD_SYS("msggwet(wieza)"); return -1;}

    if ((kl=klucz(ID_MSG_ODP))==-1) return -1;
    ipc->msg_odp=msgget(kl,IPC_CREAT | IPC_EXCL| IPC_PRAWA);
    if (ipc->msg_odp==-1) { BLAD_SYS("msgget(odp)"); return -1;}

    return 0;
}

int otworz_ipc(ipc_t *ipc){
    key_t kl;
    if ((kl=klucz(ID_SHM))==-1) return -1;
    if ((ipc->shm_id=shmget(kl,0,0))==-1) { BLAD_SYS("shmget(otworz)"); return -1;}

    if ((kl=klucz(ID_SEM))==-1) return -1;
    if ((ipc->sem_id=semget(kl,0,0))==-1) {BLAD_SYS("semget(otworz)"); return -1;}

    if ((kl=klucz(ID_MSG_WIEZA))==-1) return -1;
    if((ipc->msg_wieza=msgget(kl,0))==-1) {BLAD_SYS("msgget(otworz wieza)"); return -1;}
    if ((kl=klucz(ID_MSG_ODP))==-1) return -1;
    if((ipc->msg_odp=msgget(kl,0))==-1) {BLAD_SYS("msgget(otworz odp)"); return -1;}

    return 0;

}

stan_lotniska_t *dolacz_pam(int shm_id){
     void *p = shmat(shm_id, NULL, 0);
    if (p == (void *)-1) {
        BLAD_SYS("shmat");
        return NULL;
    }
    return (stan_lotniska_t *)p;
}

static int sem_zmien(int sem_id, int num, int zmiana)
{
    struct sembuf op = { (unsigned short)num, (short)zmiana, 0 };
    while (semop(sem_id, &op, 1) == -1) {
        if (errno == EINTR)
            continue;
        BLAD_SYS("semop");
        return -1;
    }
    return 0;
}


int sem_p(int sem_id, int num) {return sem_zmien(sem_id,num,-1);}
int sem_v(int sem_id, int num) { return sem_zmien(sem_id,num,+1);}

void sprzataj(ipc_t *ipc){
     if (ipc->shm_id != -1 && shmctl(ipc->shm_id, IPC_RMID, NULL) == -1)
        BLAD_SYS("shmctl(IPC_RMID)");
    if (ipc->sem_id != -1 && semctl(ipc->sem_id, 0, IPC_RMID) == -1)
        BLAD_SYS("semctl(IPC_RMID)");
    if (ipc->msg_wieza != -1 && msgctl(ipc->msg_wieza, IPC_RMID, NULL) == -1)
        BLAD_SYS("msgctl(IPC_RMID wieza)");
    if (ipc->msg_odp != -1 && msgctl(ipc->msg_odp, IPC_RMID, NULL) == -1)
        BLAD_SYS("msgctl(IPC_RMID odp)");
    ipc->shm_id = ipc->sem_id = ipc->msg_wieza = ipc->msg_odp = -1;
}


int wyslij_msg(int msg_id, const komunikat_t *m){
    while(msgsnd(msg_id,m,KOMUNIKAT_ROZMIAR,0)==-1){
        if (errno=EINTR) continue;
        BLAD_SYS("msgsnd");
        return -1;
    }
    return 0;
}

int odbierz_msg(int msg_id, komunikat_t *m, long typ){
    while (msgrcv(msg_id,m,KOMUNIKAT_ROZMIAR,typ,0)==-1){
        if (errno==EINTR) continue;
        BLAD_SYS("msgrcv");
        return -1;
    }
    return 0;
}