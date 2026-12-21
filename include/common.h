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

//minimalne prawa dla IPC (narazie tak, ewentualnie zmienic )
#define IPC_PRAWA 0600

//zakresy parametrow wejsciowych
#define MIN_SAMOLOT 1
#define MAX_SAMOLOT 100000  // wstepnie, doczytac dokladnie 
#define MIN_SKALA 1
#define MAX_SKALA 1000
#define MIN_ROWNOLEGLE 1
#define MAX_ROWNOLEGLE 1000  

typedef struct {
    int l_samolotow;
    int l_rownolegle;   //ile rownolegle 
    int skala_cz;    //przyspieszenie
} konfiguracja_t;

//obsluga bledow
#define BLAD_SYS(opis) do { perror(opis); } while (0)
#define BLAD_FATALNY(opis) do { perror(opis); exit(EXIT_FAILURE); } while (0)

#endif