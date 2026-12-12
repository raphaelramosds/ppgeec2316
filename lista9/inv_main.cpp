// Inversa de A por decomposicao LU
// ./inv_main.out

#include "lu.h"
#include "read_input.h"

// Inversa de A: resolve A x_j = e_j para cada coluna j
// Complexidade de tempo: O(n^4) (LU refeita em cada LU_solver)
Matriz LU_inv(const Matriz &A, int n)
{
    int i, j;
    Matriz L, U, x, e(n, 1), Ainv(n, n);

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

    return Ainv;
}

int main()
{
    int n; // dimensao da matriz
    Matriz A, b, Ainv;

    // b e lido mas nao usado
    if (!Read_input("input.cfg", n, A, b))
        return 1;

    Ainv = LU_inv(A, n);

    A.disp("A");
    Ainv.disp("A^-1");
    (A * Ainv).disp("A*A^-1");

    return 0;
}
