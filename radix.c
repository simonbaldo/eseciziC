#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Massimo numero di figli (per semplicità usiamo i caratteri ASCII stampabili)
#define ALPHABET_SIZE 128

// Struttura del Nodo
typedef struct RadixNode {
    char *label;              // L'etichetta dell'arco (può essere una stringa intera)
    bool is_end_of_word;      // True se qui finisce una parola inserita
    struct RadixNode *children[ALPHABET_SIZE]; // Puntatori ai figli
} RadixNode;

// --- Funzioni di Utilità ---

// Crea un nuovo nodo
RadixNode* createNode(const char *label, bool is_end) {
    RadixNode *node = (RadixNode*)malloc(sizeof(RadixNode));
    node->label = strdup(label ? label : ""); // Copia la stringa
    node->is_end_of_word = is_end;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        node->children[i] = NULL;
    }
    return node;
}

// Calcola la lunghezza del prefisso comune tra due stringhe
int getCommonPrefixLen(const char *s1, const char *s2) {
    int i = 0;
    while (s1[i] && s2[i] && s1[i] == s2[i]) {
        i++;
    }
    return i;
}

// --- Funzione Principale: Inserimento ---

void insert(RadixNode *root, const char *word) {
    RadixNode *current = root;
    char *remaining = strdup(word); // Lavoriamo su una copia modificabile
    
    while (*remaining) {
        int index = (int)remaining[0];
        RadixNode *child = current->children[index];

        // CASO 1: Nessun figlio inizia con questa lettera. Creiamo un nuovo arco.
        if (child == NULL) {
            current->children[index] = createNode(remaining, true);
            free(remaining);
            return;
        }

        // CASO 2: Esiste un figlio. Calcoliamo quanto condividono.
        int commonLen = getCommonPrefixLen(child->label, remaining);
        int labelLen = strlen(child->label);
        int remainLen = strlen(remaining);

        // Se il prefisso comune è minore dell'etichetta del figlio, dobbiamo SPACCARE il nodo
        if (commonLen < labelLen) {
            // 1. Creiamo il nodo "split" che conterrà la parte restante dell'etichetta originale
            // Esempio: nodo esistente "romane", inserisco "romulus". Common="rom". Split="ane".
            RadixNode *splitNode = createNode(child->label + commonLen, child->is_end_of_word);
            
            // 2. Il nodo split eredita i figli del nodo originale
            for (int i = 0; i < ALPHABET_SIZE; i++) {
                splitNode->children[i] = child->children[i];
                child->children[i] = NULL; // Resetta i figli del nodo originale
            }

            // 3. Aggiorniamo il nodo originale ("rom")
            child->label[commonLen] = '\0'; // Tagliamo la stringa
            child->is_end_of_word = false;  // "rom" non è una parola finita (in questo caso)
            
            // 4. Colleghiamo il nodo split ("ane") come figlio di "rom"
            child->children[(int)splitNode->label[0]] = splitNode;
        }

        // Adesso current punta al nodo con prefisso comune (es. "rom").
        // Dobbiamo gestire il resto della parola inserita (es. "ulus" da "romulus")
        
        if (commonLen == remainLen) {
            // La parola inserita finisce esattamente qui (es. inserisco "rom" e c'è già "rom")
            child->is_end_of_word = true;
            free(remaining);
            return;
        } else {
            // C'è ancora del testo da inserire. 
            // Aggiorniamo 'remaining' togliendo la parte comune e cicliamo ancora
            char *nextPart = strdup(remaining + commonLen);
            free(remaining);
            remaining = nextPart;
            current = child; // Scendiamo nell'albero
        }
    }
}

// --- Funzione di Stampa (Visualizzazione) ---

void printTreeRecursive(RadixNode *node, int level) {
    // Stampa indentazione
    for (int i = 0; i < level; i++) printf("    ");
    
    // Stampa etichetta e indicatore di fine parola
    if (level == 0) printf("(ROOT)\n");
    else printf("|-- %s %s\n", node->label, node->is_end_of_word ? "*" : "");

    // Ricorsione sui figli
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            printTreeRecursive(node->children[i], level + 1);
        }
    }
}

// --- Main ---

int main() {
    RadixNode *root = createNode("", false);

    printf("--- Inserimento Termini ---\n");
    
    const char *words[] = {"test", "team", "tecnica", "toast", "tostapane"};
    int n = sizeof(words) / sizeof(words[0]);

    for (int i = 0; i < n; i++) {
        printf("Inserisco: %s\n", words[i]);
        insert(root, words[i]);
    }

    printf("\n--- Struttura Radix Tree ---\n");
    printf("( * indica la fine di una parola valida )\n\n");
    printTreeRecursive(root, 0);

    // Nota: in un programma reale bisognerebbe implementare una funzione per liberare la memoria.
    return 0;
}
