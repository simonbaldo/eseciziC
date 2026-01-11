#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define ALPHABET_SIZE 128

// --- Strutture Dati ---

typedef struct RadixNode {
    char *label;
    bool is_end_of_word;
    struct RadixNode *children[ALPHABET_SIZE];
} RadixNode;

// --- Funzioni Core ---

RadixNode* createNode(const char *label, bool is_end) {
    RadixNode *node = (RadixNode*)malloc(sizeof(RadixNode));
    node->label = strdup(label ? label : "");
    node->is_end_of_word = is_end;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        node->children[i] = NULL;
    }
    return node;
}

int getCommonPrefixLen(const char *s1, const char *s2) {
    int i = 0;
    while (s1[i] && s2[i] && s1[i] == s2[i]) {
        i++;
    }
    return i;
}

void insert(RadixNode *root, const char *word) {
    RadixNode *current = root;
    char *remaining = strdup(word);
    
    while (*remaining) {
        int index = (int)remaining[0];
        
        // Controllo sicurezza indice array
        if (index < 0 || index >= ALPHABET_SIZE) {
            free(remaining);
            return;
        }

        RadixNode *child = current->children[index];

        // CASO 1: Nessun arco esistente per questa lettera
        if (child == NULL) {
            current->children[index] = createNode(remaining, true);
            free(remaining);
            return;
        }

        // CASO 2: Arco esistente, calcoliamo prefisso comune
        int commonLen = getCommonPrefixLen(child->label, remaining);
        int labelLen = strlen(child->label);
        int remainLen = strlen(remaining);

        // Se il prefisso comune è più corto dell'etichetta attuale -> SPLIT
        if (commonLen < labelLen) {
            RadixNode *splitNode = createNode(child->label + commonLen, child->is_end_of_word);
            
            // Trasferiamo i figli
            for (int i = 0; i < ALPHABET_SIZE; i++) {
                splitNode->children[i] = child->children[i];
                child->children[i] = NULL;
            }

            // Aggiorniamo il nodo corrente (padre)
            child->label[commonLen] = '\0'; 
            child->is_end_of_word = false;  
            
            // Colleghiamo il nodo splittato
            child->children[(int)splitNode->label[0]] = splitNode;
        }

        // Gestione del resto della parola inserita
        if (commonLen == remainLen) {
            // La parola finisce esattamente qui
            child->is_end_of_word = true;
            free(remaining);
            return;
        } else {
            // Scendiamo nel livello successivo
            char *nextPart = strdup(remaining + commonLen);
            free(remaining);
            remaining = nextPart;
            current = child;
        }
    }
    free(remaining); // Pulizia finale in caso di stringa vuota
}

// --- Funzione di Stampa ---

void printTreeRecursive(RadixNode *node, int level) {
    for (int i = 0; i < level; i++) printf("    ");
    
    if (level == 0) printf("(ROOT)\n");
    else printf("|-- %s %s\n", node->label, node->is_end_of_word ? "(*)" : "");

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            printTreeRecursive(node->children[i], level + 1);
        }
    }
}

// --- Main Interattivo ---

int main() {
    RadixNode *root = createNode("", false);
    char buffer[100]; // Buffer per l'input utente

    printf("=== RADIX TREE INTERATTIVO ===\n");
    printf("Inserisci una parola e premi INVIO.\n");
    printf("Digita 'fine' per terminare il programma.\n\n");

    while (1) {
        printf("Inserisci parola: ");
        
        // Legge l'input da tastiera
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            break;
        }

        // Rimuove il carattere newline '\n' lasciato da fgets
        buffer[strcspn(buffer, "\n")] = 0;

        // Controllo stringa vuota
        if (strlen(buffer) == 0) continue;

        // Controllo condizione di uscita
        if (strcmp(buffer, "fine") == 0) {
            printf("Uscita in corso... Arrivederci!\n");
            break;
        }

        // Inserimento
        insert(root, buffer);

        // Stampa immediata dell'albero
        printf("\n--- Struttura Albero ---\n");
        printTreeRecursive(root, 0);
        printf("------------------------\n\n");
    }

    return 0;
}
