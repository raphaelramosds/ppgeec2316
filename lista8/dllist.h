#ifndef DLLIST_H
#define DLLIST_H

#include <stdlib.h>

typedef struct dll_node {
    int key;
    struct dll_node *prev;
    struct dll_node *next;
} DllNode;

// Lista Duplamente Ligada (DLL)
typedef struct dll_list {
    DllNode *head;
    DllNode *tail;
    int size;
} DllList;

// Cria a lista com as chaves na ordem dada (keys[0] fica na cabeca)
static inline DllList *dll_init(const int *keys, int n) {
    DllList *l = (DllList *)malloc(sizeof(DllList));
    if (!l) return NULL;
    l->head = NULL;
    l->tail = NULL;
    l->size = 0;

    for (int i = 0; i < n; i++) {
        DllNode *node = (DllNode *)malloc(sizeof(DllNode));
        if (!node) exit(EXIT_FAILURE);
        node->key = keys[i];
        node->prev = l->tail;
        node->next = NULL;
        // insere no fim
        if (l->tail) l->tail->next = node;
        else l->head = node;
        l->tail = node;
        l->size++;
    }
    return l;
}

// Libera todos os nos e a propria lista
static inline void dll_free(DllList *l) {
    if (!l) return;
    DllNode *curr = l->head;
    while (curr != NULL) {
        DllNode *next = curr->next;
        free(curr);
        curr = next;
    }
    free(l);
}

// Busca key a partir da cabeca
// Retorna o no (ou NULL) e grava em *pos a posicao 1-indexada (0 se ausente)
static inline DllNode *dll_search(const DllList *l, int key, int *pos) {
    int r = 1;
    for (DllNode *curr = l->head; curr != NULL; curr = curr->next, r++) {
        if (curr->key == key) {
            if (pos) *pos = r;
            return curr;
        }
    }
    if (pos) *pos = 0;
    return NULL;
}

// Troca x com o seu anterior
static inline void dll_swap(DllList *l, DllNode *x) {
    DllNode *a = x->prev;
    if (a == NULL) return; // x ja esta na cabeca
    DllNode *p = a->prev;
    DllNode *n = x->next;

    if (p) p->next = x;
    else l->head = x;
    if (n) n->prev = a;
    else l->tail = a;

    x->prev = p;
    x->next = a;
    a->prev = x;
    a->next = n;
}

#endif
