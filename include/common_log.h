#ifndef COMMON_LOG
#define COMMON_LOG
#include "common.h"

//otwierania do zapisu logow
int otworz_log(void);

//wysyla jedna linie log
void zapisz_log(int fd, const char *format,...);
#endif