//Hash function with FNV algoritm -
#include <stdio.h>
#include <string.h>

unsigned int minimal_hash(const char *str) {
    // Valore iniziale (Offset Basis)
    unsigned int hash = 2166136261u;
    // Un numero primo grande per diffondere i bit
    const unsigned int fnv_prime = 16777619u;

    while (*str) {
        //printf("Valore char %d\n",(unsigned char)(*str));
        // 1. Operazione XOR con il carattere corrente
        hash ^= (unsigned char)(*str);
        
        // 2. Moltiplicazione per il numero primo
        hash *= fnv_prime;
        
        str++;
    }

    return hash;
}

int main() {
    char parola[50];
    while (1)  {
       printf("Inserisci una frase: ");

        // Legge l'input da tastiera
        if (fgets(parola, sizeof(parola), stdin) == NULL) {
            break;
        }

        // Rimuove il carattere newline '\n' lasciato da fgets
        parola[strcspn(parola, "\n")] = 0;

        // Controllo stringa vuota
        if (strlen(parola) == 0) continue;

        // Controllo condizione di uscita
        if (strcmp(parola, "fine") == 0) {
            printf("Termine programma...\n");
            break;
        }

        printf("Hash di '%s': %u\n", parola, minimal_hash(parola));
    }
    return 0;   
}
