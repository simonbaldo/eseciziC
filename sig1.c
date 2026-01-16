//Esempio di disabiltazione dei segnali
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

int main() {
    sigset_t set;
    sigemptyset(&set);          // Svuota il set
    sigaddset(&set, SIGINT);    // Aggiungi Ctrl+C al set

    // Blocca il segnale SIGINT
    sigprocmask(SIG_BLOCK, &set, NULL);

    printf("Operazione critica in corso... Ctrl+C è disabilitato.\n");
    sleep(5); // In questo intervallo il segnale non verrà consegnato

    // Sblocca il segnale
    sigprocmask(SIG_UNBLOCK, &set, NULL);
    printf("Ora puoi chiudermi con Ctrl+C.\n");

    return 0;
}
