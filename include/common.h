#ifndef COMMON_H
#define COMMON_H

#define _GNU_SOURCE

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/msg.h>

#include <time.h>

//minimalne prawa dla IPC (narazie tak, ewentualnie zmienic )
#define IPC_PRAWA 0600

//zakresy parametrow wejsciowych
#define MIN_SAMOLOT 1
#define MAX_SAMOLOT 100000  // wstepnie, doczytac dokladnie 
#define MIN_SKALA 1
#define MAX_SKALA 1000
#define MIN_ROWNOLEGLE 1
#define MAX_ROWNOLEGLE 1000  

//wazne stale potrzebne w projekcie
#define MAX_STANOWISK 12
#define IPC_SCIEZKA "."
#define ID_SHM 'S'
#define ID_SEM 'M'
#define ID_MSG_WIEZA 'W'
#define ID_MSG_ODP 'O'

//semafory
#define SEM_MUTEX_SHM 0 //ochrona pamieci dzielonej
#define SEM_PAS 1 //do pasa startowego
#define SEM_STANOWISKA 2 //stanowiska postojowe
#define SEM_PULA 3
#define LICZBA_SEM 4

#define SCIEZKA_LOG "/tmp/lotnisko_log.fifo"
#define LOG_LINIA_MAX 256
#define PLIK_LOG "logs/symulacja.log"

//jakie stany moze miec pas startowy
typedef enum{PAS_WOLNY=0, PAS_LADOWANIE, PAS_START, PAS_ZAMKNIETY} stan_pasa_t;

//stan lotniska
typedef struct{
    stan_pasa_t stan_pasa;
    int lotnisko_otwarte;
    int stanowiska[MAX_STANOWISK];
    long licznik_ladowan;
    long licznik_start;
    long licznik_przekierowan;
    int skala_cz;
    long long czas_start;  //rozpoczecie symulacji
} stan_lotniska_t;

//komunikat
typedef struct{
    long mtype;
    pid_t pid;
    int akcja;
    int dane;
} komunikat_t;

typedef struct {
    int l_samolotow;
    int l_rownolegle;   //ile rownolegle 
    int skala_cz;    //przyspieszenie
} konfiguracja_t;


//zadania do wiezy, im mniejszy tym wazniejszy
typedef enum {ZAD_AWARIA=1,ZAD_PALIWO,ZAD_PLANOWO,ZAD_OPOZNIONE,ZAD_KONIEC} priorytet_t;
//akcje
typedef enum {AK_LADOWANIE=1,AK_START,AK_KONIEC } akcja_t;
//typy samolotow
typedef enum {WASKOKADLUBOWY=0,SZEROKOKADLUBOWY} typ_samolotu_t;

#define ODSTEP_PASA_MIN 1.5 //minuty zajetosci pasa na operacje
#define TURNAROUND_MIN 30.0  //testowe pozniej do zmienienia


//obsluga bledow
#define BLAD_SYS(opis) do { perror(opis); } while (0)
#define BLAD_FATALNY(opis) do { perror(opis); exit(EXIT_FAILURE); } while (0)
#define KOMUNIKAT_ROZMIAR (sizeof(komunikat_t)- sizeof(long))
#endif