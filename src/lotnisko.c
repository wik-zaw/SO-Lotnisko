//pierwsze testowe

#include "common_validacja.h"

int main(int argc, char **argv)
{
    konfiguracja_t kfg;

    if (wczytaj_konfiguracje(argc, argv, &kfg) != 0)
        return EXIT_FAILURE;

    printf("Konfiguracja OK: samoloty=%d, rownolegle=%d, skala=%d\n",
           kfg.l_samolotow, kfg.l_rownolegle, kfg.skala_cz);
    return EXIT_SUCCESS;
}