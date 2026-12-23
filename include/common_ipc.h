#ifndef COMMON_IPC
#define COMMON_IPC

#include "common.h"


typedef struct {
    int shm_id;
    int sem_id;
    int msg_wieza;
    int msg_odp;
} ipc_t;

//tworzenie klucza
key_t klucz(int id);
//tworzenie obiektow
int utworz_ipc(ipc_t *ipc, int pula_samolotow);

//jesli istnieja obiekty
int otworz_ipc(ipc_t *ipc);

//dolaczanie pamieci
stan_lotniska_t *dolacz_pam(int shm_id);

//operacja na semoforach, opuszczanie i podnosienie
int sem_p(int sem_id, int num);
int sem_v(int sem_id, int num);

//usuwanie obiektow
void sprzataj(ipc_t *ipc);

int wyslij_msg(int msg_id, const komunikat_t *m);
int odbierz_msg(int msg_id,komunikat_t *m, long typ);
#endif