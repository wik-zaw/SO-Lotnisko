#include "common_validacja.h"
#include <stdarg.h>
#include <sys/resource.h>

#define WATKI_NA_SAMOLOT 4 //wstepnie

void zglos_blad_user(const char *format, ...){
    va_list args;
    va_start(args, format);
    fprintf(stderr, "BLAD: ");
    vfprintf(stderr, format, args);
    fprintf(stderr, "\n");
    va_end(args);

}

int pars_liczba(const char *tekst, long min, long max, const char *nazwa,long *wynik){
    char *koniec=NULL;
     if (tekst == NULL || *tekst == '\0') {
        zglos_blad_user("%s: pusta wartosc", nazwa);
        return -1;
    }

    errno = 0;
    long v = strtol(tekst, &koniec, 10);
    if (*koniec != '\0') {
        zglos_blad_user("%s: '%s' nie jest liczba calkowita", nazwa, tekst);
        return -1;
    }
    if (errno == ERANGE) {
        zglos_blad_user("%s: liczba '%s' jest zbyt duza", nazwa, tekst);
        return -1;
    }
    if (v < min || v > max) {
        zglos_blad_user("%s: %ld poza zakresem [%ld, %ld]", nazwa, v, min, max);
        return -1;
    }
    *wynik = v;
    return 0;
}


int wczytaj_konfiguracje(int argc, char **argv, konfiguracja_t *kfg){
    long sam;
    long row; //rownolegle
    long skala;

    if (argc != 4) {
        fprintf(stderr, "Uzycie: %s <samoloty %d-%d> <rownolegle %d-%d> <skala %d-%d>\n",
                argv[0], MIN_SAMOLOT, MAX_SAMOLOT,
                MIN_ROWNOLEGLE, MAX_ROWNOLEGLE, MIN_SKALA, MAX_SKALA);
        return -1;
    }


    if (pars_liczba(argv[1], MIN_SAMOLOT, MAX_SAMOLOT, "samoloty", &sam) != 0) return -1;
    if (pars_liczba(argv[2], MIN_ROWNOLEGLE, MAX_ROWNOLEGLE, "rownolegle", &row) != 0) return -1;
    if (pars_liczba(argv[3], MIN_SKALA, MAX_SKALA, "skala", &skala) != 0) return -1;

    //mieszczenie sie w limicie
    struct rlimit rl;
    if (getrlimit(RLIMIT_NPROC, &rl) == -1) {
        BLAD_SYS("getrlimit(RLIMIT_NPROC)");
        return -1;
    }
    long potrzeba = row * (1 + WATKI_NA_SAMOLOT);
    if (rl.rlim_cur != RLIM_INFINITY && potrzeba > (long)rl.rlim_cur) {
        zglos_blad_user("rownolegle=%ld wymaga ok. %ld procesow/watkow, limit to %ld",
                               row, potrzeba, (long)rl.rlim_cur);
        return -1;
    }
    //do struktury konfiguracja
    kfg->l_samolotow  = (int)sam;
    kfg->l_rownolegle = (int)row;
    kfg->skala_cz     = (int)skala;
    return 0;
}
