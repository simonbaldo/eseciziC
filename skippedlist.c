#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LEVEL 4
#define P 0.5

// Struttura del Nodo
typedef struct Node {
    int value;
    struct Node **forward; // Array di puntatori per i diversi livelli
} Node;

// Struttura della Skip List
typedef struct SkipList {
    int level;
    Node *header;
} SkipList;

// Funzione per creare un nuovo nodo
Node* createNode(int level, int value) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->value = value;
    // Alloca l'array di puntatori per il numero di livelli specificato
    n->forward = (Node **)malloc(sizeof(Node*) * (level + 1));
    for (int i = 0; i <= level; i++) {
        n->forward[i] = NULL;
    }
    return n;
}

// Inizializza la Skip List
SkipList* createSkipList() {
    SkipList *list = (SkipList *)malloc(sizeof(SkipList));
    list->level = 0;
    // Nodo header con valore sentinella -1
    list->header = createNode(MAX_LEVEL, -1);
    return list;
}

// Genera un livello casuale per il nuovo nodo
int randomLevel() {
    int lvl = 0;
    while ((float)rand() / RAND_MAX < P && lvl < MAX_LEVEL) {
        lvl++;
    }
    return lvl;
}

// Inserimento di un valore
void insert(SkipList *list, int value) {
    Node *update[MAX_LEVEL + 1];
    Node *current = list->header;

    // Parti dal livello più alto e scendi
    for (int i = list->level; i >= 0; i--) {
        while (current->forward[i] != NULL && current->forward[i]->value < value) {
            current = current->forward[i];
        }
        update[i] = current;
    }

    current = current->forward[0];

    // Se il valore non è già presente, inseriscilo
    if (current == NULL || current->value != value) {
        int rlevel = randomLevel();

        if (rlevel > list->level) {
            for (int i = list->level + 1; i <= rlevel; i++) {
                update[i] = list->header;
            }
            list->level = rlevel;
        }

        Node *n = createNode(rlevel, value);
        for (int i = 0; i <= rlevel; i++) {
            n->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = n;
        }
        printf("Inserito valore: %d (Livello: %d)\n", value, rlevel);
    }
}

// Stampa la struttura della Skip List a terminale
void displayList(SkipList *list) {
    printf("\n--- Struttura Skip List ---\n");
    for (int i = 0; i <= list->level; i++) {
        Node *node = list->header->forward[i];
        printf("Livello %d: ", i);
        while (node != NULL) {
            printf("%d ", node->value);
            node = node->forward[i];
        }
        printf("\n");
    }
    printf("---------------------------\n\n");
}

// Funzione per cercare un valore nella Skip List
Node* search(SkipList *list, int value) {
    Node *current = list->header;

    // Partiamo dal livello più alto della lista
    for (int i = list->level; i >= 0; i--) {
        // Finché il nodo successivo a questo livello ha un valore minore di quello cercato, procediamo
        while (current->forward[i] != NULL && current->forward[i]->value < value) {
            current = current->forward[i];
        }
    }

    // Ci spostiamo al livello 0 sul nodo che dovrebbe contenere il valore
    current = current->forward[0];

    // Controlliamo se il valore trovato è quello cercato
    if (current != NULL && current->value == value) {
        printf("Elemento %d TROVATO.\n", value);
        return current;
    } else {
        printf("Elemento %d NON trovato.\n", value);
        return NULL;
    }
}

int main() {
    srand((unsigned)time(NULL));

    SkipList *list = createSkipList();

    insert(list, 3);
    insert(list, 6);
    insert(list, 7);
    insert(list, 9);
    insert(list, 12);
    insert(list, 19);
    insert(list, 17);

    displayList(list);

// --- ESEMPI DI RICERCA ---
    printf("Esecuzione ricerche:\n");
    search(list, 12); // Valore esistente
    search(list, 15); // Valore non esistente
    search(list, 3);  // Valore di testa
    search(list, 19); // Valore di coda

    return 0;
}
