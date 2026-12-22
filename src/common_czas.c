#include "common_czas.h"

long long czas_teraz(void){
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1) {
        BLAD_SYS("clock_gettime");
        return 0;
    }
    return (long long)ts.tv_sec * 1000000000LL + ts.tv_nsec;
}


// czas_sym_min= (teraz - start) *skala, przeliczone na min


double czas_sym_min(const stan_lotniska_t *stan){
   double rzecz_s= (double)(czas_teraz()- stan->czas_start)/1e9;
   return rzecz_s* stan->skala_cz/60.0;
}

/*
  Pseudokod:
   rzeczywiste_s = minuty * 60 / skala
   nanosleep(rzeczywiste_s)
  jeśli przerwane sygnałem (EINTR) -> dośpij pozostały czas
 */

 void czekaj_min(const stan_lotniska_t *stan, double minuty){
    double s=minuty*60 /stan->skala_cz;
    struct timespec req,rem;
    req.tv_sec  = (time_t)s;
    req.tv_nsec = (long)((s - (double)req.tv_sec) * 1e9);
    while (nanosleep(&req, &rem) == -1) {
        if (errno != EINTR) { BLAD_SYS("nanosleep"); return; }
        req = rem;
    }
 }