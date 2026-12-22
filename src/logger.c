#include "common.h"
#include <fcntl.h>
#include <signal.h>
#include <sys/stat.h>

/* pseudokod
mkfifo
otworz plik logu
otworz do odczytu - blokowanie do pierwszego pisarza
petla -> read ->write
gdy read zwroci 0 - koniec
unlink
*/

int main(void){
    signal(SIGPIPE,SIG_IGN);
    if (mkfifo(SCIEZKA_LOG, IPC_PRAWA) == -1 && errno != EEXIST)
        BLAD_FATALNY("mkfifo");
    
    int plik=open(PLIK_LOG,O_WRONLY | O_CREAT|O_APPEND,0644);
    if (plik==-1) BLAD_FATALNY("open(plik logu)");

    int fifo =open(SCIEZKA_LOG,O_RDWR);
    if (fifo==-1) BLAD_FATALNY("open(fifo)");

    char bufor[LOG_LINIA_MAX*4];
    for (;;) {
        ssize_t n = read(fifo, bufor, sizeof(bufor));
        if (n == -1) {
            if (errno == EINTR) continue;
            BLAD_SYS("read(FIFO)");
            break;
        }
        if (n == 0) break;
        if (write(plik, bufor, (size_t)n) == -1) BLAD_SYS("write(plik)");
        if (memmem(bufor, (size_t)n, "KONIEC_LOGU", 11) != NULL) break;
    }

    close(fifo);
    close(plik);
    unlink(SCIEZKA_LOG);
    return EXIT_SUCCESS;
   
}