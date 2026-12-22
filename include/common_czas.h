#ifndef COMMON_CZAS
#define COMMON_CZAS
#include "common.h"


//aktualny czas rzeczywisty
long long czas_teraz(void);

//czas symulacji w minutach
double czas_sym_min(const stan_lotniska_t *stan);

//czekanie symulacji w min
void czekaj_min(const stan_lotniska_t *stan, double minuty);


#endif