#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "dllist.h"

// Move To Front
// Custo: r para achar a chave na posicao r + (r - 1) trocas adjacentes = 2r - 1
// Retorna o custo do acesso (0 se a chave nao existir)
static long mtf_access(DllList *l, int key)
{
    int r;
    DllNode *x = dll_search(l, key, &r);
    if (x == NULL)
        return 0;

    long cost = r;
    while (x->prev != NULL)
    {
        dll_swap(l, x);
        cost++;
    }
    return cost;
}

// Foresee (offline): ordena a lista uma unica vez pela frequencia
static long foresee_sort(DllList *l, const int *freq)
{
    long cost = 0;

    DllNode *curr = l->head ? l->head->next : NULL;
    while (curr != NULL)
    {
        DllNode *next = curr->next;
        while (curr->prev != NULL && freq[curr->prev->key] < freq[curr->key])
        {
            dll_swap(l, curr);
            cost++;
        }
        curr = next;
    }
    return cost;
}

// Acesso no foresee: custo r, sem trocas
static long foresee_access(DllList *l, int key)
{
    int r;
    dll_search(l, key, &r);
    return r;
}

// Sequencia de n acessos sobre uma lista com m chaves (1..m)
// ciclic = 0: chaves sorteadas de forma uniforme
// ciclic = 1: chaves ciclicas (m, m-1, ..., 1, m, m-1, ...)
static void simulacao(int n, int m, int ciclic)
{
    int *keys = (int *)malloc((size_t)m * sizeof(int));
    for (int i = 0; i < m; i++)
        // lista de chaves em sequencia com os proprios indices 1..m
        keys[i] = i + 1;
    DllList *l = dll_init(keys, m);

    // copia da lista: mesmas chaves, mesma ordem
    DllList *l_foresee = dll_init(keys, m);

    // as requisicoes sao geradas antes para o foresee poder ver o futuro
    int *req = (int *)malloc((size_t)n * sizeof(int));
    for (int t = 0; t < n; t++)
    {
        if (ciclic)
            // a chave pedida e sempre a ultima da lista do MTF
            req[t] = m - (t % m);
        else
            req[t] = (rand() % m) + 1;
    }

    // frequencia de cada chave na sequencia inteira
    int *freq = (int *)calloc((size_t)(m + 1), sizeof(int));
    for (int t = 0; t < n; t++)
        freq[req[t]]++;

    long cost = 0;
    long cost_foresee = foresee_sort(l_foresee, freq);
    for (int t = 0; t < n; t++)
    {
        cost += mtf_access(l, req[t]);
        cost_foresee += foresee_access(l_foresee, req[t]);
    }

    printf("Simulacao: N = %d acessos | M = %d chaves | %s\n", n, m,
           ciclic ? "ciclic" : "uniform");
    printf("custo_mtf     = %ld\n", cost);
    printf("custo_foresee = %ld\n", cost_foresee);

    // taxa de competitividade (limite teorico do MTF: 4)
    double ratio = (cost_foresee > 0) ? (double)cost / (double)cost_foresee : 0.0;
    printf("razao (MTF / Foresee) = %.4f\n", ratio);

    dll_free(l);
    dll_free(l_foresee);
    free(freq);
    free(req);
    free(keys);
}

int main(int argc, char **argv)
{
    int n = 1000;    // quantidade de acessos
    int m = 10;      // tamanho da lista
    int ciclic = 0; // padrao: --uniform
    int pos = 0;     // argumentos posicionais lidos

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--uniform") == 0)
            ciclic = 0;
        else if (strcmp(argv[i], "--ciclic") == 0)
            ciclic = 1;
        else if (strncmp(argv[i], "--", 2) == 0)
        {
            fprintf(stderr, "Flag desconhecida: %s\n", argv[i]);
            return 1;
        }
        else if (pos == 0)
        {
            n = atoi(argv[i]);
            pos++;
        }
        else if (pos == 1)
        {
            m = atoi(argv[i]);
            pos++;
        }
    }

    if (n <= 0 || m <= 0)
    {
        fprintf(stderr, "Uso: %s [N] [M] [--uniform | --ciclic] (N e M inteiros positivos)\n", argv[0]);
        return 1;
    }

    srand((unsigned int)time(NULL));

    simulacao(n, m, ciclic);
    return 0;
}
