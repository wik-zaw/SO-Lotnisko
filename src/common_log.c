#include "common_log.h"
#include <stdarg.h>
#include <fcntl.h>


int otworz_log(void){
    int fd=open(SCIEZKA_LOG,O_WRONLY);
    if (fd==-1){
        BLAD_SYS("open(log)");
    }
    return fd;
}

/* Pseudokod : zbuduj linie, jedno wywolanie write, jesli EINTR powtorz*/
void zapisz_log(int fd, const char *format,...){
    char bufor[LOG_LINIA_MAX];
    va_list args;

    int n = snprintf(bufor, sizeof(bufor), "[%d] ", (int)getpid());
    va_start(args, format);
    n += vsnprintf(bufor + n, sizeof(bufor) - (size_t)n - 1, format, args);
    va_end(args);


    if (n > (int)sizeof(bufor) - 2)
        n = (int)sizeof(bufor) - 2;
    bufor[n++] = '\n';

    while (write(fd, bufor, (size_t)n) == -1) {
        if (errno == EINTR) continue;
        if (errno == EPIPE) return;       //logger zakonczony 
        BLAD_SYS("write(log)");
        return;
    }
}