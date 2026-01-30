#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LEVEL 3
#define P 0.5

typedef struct Node {
    int value;
    struct Node **forward;
} Node;

typedef struct SkipList {
    int level;
    Node *header;
} SkipList;

Node* createNode(int level, int value) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->value = value;
    n->forward = (Node **)malloc(sizeof(Node*) * (level + 1));
    for (int i = 0; i <= level; i++) n->forward[i] = NULL;
    return n;
}

SkipList* createSkipList() {
    SkipList *list = (SkipList *)malloc(sizeof(SkipList));
    list->level = 0;
    list->header = createNode(MAX_LEVEL, -1);
    return list;
}

int randomLevel() {
    int lvl = 0;
    while ((float)rand() / RAND_MAX < P && lvl < MAX_LEVEL) lvl++;
    return lvl;
}

void insertDettagliato(SkipList *list, int value) {
    // L'array 'update' conterrà i nodi che si trovano a "sinistra" del nuovo nodo in ogni livello
    Node *update[MAX_LEVEL + 1];
    Node *current = list->header;

    printf(">>> INSERIMENTO VALORE: %d\n", value);
    printf("  1. Ricerca dei predecessori (update array):\n");

    // FASE 1: Scansione dall'alto verso il basso
    for (int i = list->level; i >= 0; i--) {
        while (current->forward[i] != NULL && current->forward[i]->value < value) {
            current = current->forward[i];
        }
        update[i] = current; // Salvo il nodo precedente per questo livello
        printf("     Livello %d: l'ultimo nodo con valore < %d e' [%d]\n", i, value, update[i]->value);
    }

    current = current->forward[0];

    // FASE 2: Controllo duplicati e creazione nodo
    if (current == NULL || current->value != value) {
        int rlevel = randomLevel();
        printf("  2. Livello scelto casualmente per il nuovo nodo: %d\n", rlevel);

        // Se il nuovo livello è superiore al massimo attuale della lista
        if (rlevel > list->level) {
            for (int i = list->level + 1; i <= rlevel; i++) {
                update[i] = list->header;
            }
            list->level = rlevel;
        }

        // Creazione nuovo nodo
        Node *n = createNode(rlevel, value);

        // FASE 3: Aggiornamento dei puntatori (il "taglia e cuci")
        printf("  3. Ricollegamento puntatori:\n");
        for (int i = 0; i <= rlevel; i++) {
            // Il nuovo nodo punta a ciò a cui puntava il suo predecessore
            n->forward[i] = update[i]->forward[i];
            // Il predecessore ora punta al nuovo nodo
            update[i]->forward[i] = n;
            printf("     Livello %d: [%d] ora punta a [%d]\n", i, update[i]->value, n->value);
        }
    }
    printf("Inserimento completato.\n\n");
}

void display(SkipList *list) {
    printf("--- STATO ATTUALE SKIP LIST ---\n");
    for (int i = list->level; i >= 0; i--) {
        Node *node = list->header->forward[i];
        printf("L%d: ", i);
        while (node != NULL) {
            printf("[%d] -> ", node->value);
            node = node->forward[i];
        }
        printf("NULL\n");
    }
    printf("-------------------------------\n\n");
}

int main() {
    srand(time(NULL));
    SkipList *list = createSkipList();

    insertDettagliato(list, 10);
    insertDettagliato(list, 20);
    insertDettagliato(list, 15);

    display(list);
    return 0;
}
