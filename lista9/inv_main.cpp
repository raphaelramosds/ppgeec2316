// Inversa de A por decomposicao LU e LUP
// ./inv_main.out [arquivo.cfg]  (padrao: exemplo_pivot_nao_nulo.cfg)

#include <iostream>

#include "lup.h"
#include "read_input.h"

// Inversa de A: resolve A x_j = e_j para cada coluna j (LU)
// Complexidade de tempo: O(n^4) (LU refeita em cada LU_solver)
void LU_inv(const Matriz &A, Matriz &Ainv, int n)
{
    int i, j;
    Matriz L, U, x, e(n, 1);

    Ainv = Matriz(n, n);

    for (j = 0; j < n; j++)
    {
        // e_j: coluna j da identidade
        for (i = 0; i < n; i++)
            e(i, 0) = (i == j) ? 1.0 : 0.0;

        LU_solver(A, e, L, U, x, n);

        // x_j vira a coluna j da inversa
        for (i = 0; i < n; i++)
            Ainv(i, j) = x(i, 0);
    }
}

// Inversa de A: resolve A x_j = e_j para cada coluna j (LUP)
// Retorna false se A for singular
// Complexidade de tempo: O(n^4) (LUP refeita em cada LUP_solver)
bool LUP_inv(const Matriz &A, Matriz &Ainv, int n)
{
    int i, j;
    Matriz P, L, U, x, e(n, 1);

    Ainv = Matriz(n, n);

    for (j = 0; j < n; j++)
    {
        // e_j: coluna j da identidade
        for (i = 0; i < n; i++)
            e(i, 0) = (i == j) ? 1.0 : 0.0;

        if (!LUP_solver(A, e, P, L, U, x, n))
            return false;

        // x_j vira a coluna j da inversa
        for (i = 0; i < n; i++)
            Ainv(i, j) = x(i, 0);
    }

    return true;
}

int main(int argc, char *argv[])
{
    int n; // dimensao da matriz
    Matriz A, b, Ainv;

    // b e lido mas nao usado
    const char *arquivo = (argc > 1) ? argv[1] : "exemplo_pivot_nao_nulo.cfg";

    if (!Read_input(arquivo, n, A, b))
        return 1;

    A.disp("A");

    // LU (sem pivoteamento)
    LU_inv(A, Ainv, n);
    Ainv.disp("A^-1 (LU)");
    (A * Ainv).disp("A*A^-1 (LU)");

    // LUP (pivoteamento parcial)
    if (!LUP_inv(A, Ainv, n))
    {
        std::cerr << "LUP: matriz A singular\n";
        return 1;
    }
    Ainv.disp("A^-1 (LUP)");
    (A * Ainv).disp("A*A^-1 (LUP)");

    return 0;
}
