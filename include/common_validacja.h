#ifndef COMMON_VALIDACJA_H
#define COMMON_VALIDACJA_H

#include "common.h"

//wlasna obsluga bledow user
void zglos_blad_user(const char *format,...);

//parsowanie tekstu na liczbe
int pars_liczba(const char *tekst, long min, long max, const char *nazwa,long *wynik);
//wczytanie arg
int wczytaj_konfiguracje(int argc, char **argv, konfiguracja_t *kfg);
#endif