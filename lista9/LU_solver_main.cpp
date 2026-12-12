// Resolucao do sistema Ax = b por decomposicao LU
// ./LU_solve_main.out

#include "matriz.h"
#include "read_input.h"

// Eliminacao de Gauss (sem pivoteamento)
// Complexidade de tempo: O(n^2)
void Gauss_eliminar(Matriz &U, Matriz &L, int n, int l_p, int c_p)
{
    double pivot = U(l_p, c_p);
    int l, k;

    // eliminar elementos abaixo do pivot
    for (l = l_p + 1; l < n; l++)
    {
        // fator multiplicativo (matriz L)
        double lm = U(l, c_p) / pivot;
        L(l, c_p) = lm;

        // substracao da linha l - linha l_p
        for (k = c_p; k < n; k++)
            U(l, k) -= lm * U(l_p, k);
    }
}

// A = L U
// Complexidade de tempo: O(n^3)
void LU_decompor(const Matriz &A, Matriz &L, Matriz &U, int n)
{
    int i;

    // U parte de uma copia de A e recebe a eliminacao
    U = A;

    // L comeca como identidade
    L = Matriz(n, n);
    for (i = 0; i < n; i++)
        L(i, i) = 1.0;

    for (i = 0; i < n; i++)
        Gauss_eliminar(U, L, n, i, i);
}

int main()
{
    int n;
    int i,j;
    Matriz A, b, L, U, y, x;

    if (!Read_input("input.cfg", n, A, b))
        return 1;

    // Decomposicao LU da matriz A
    LU_decompor(A, L, U, n);

    A.disp("A");
    b.disp("b");
    L.disp("L");
    U.disp("U");
    (L * U).disp("L*U");

    // Ly = b (substituicao direta)
    y.data.assign(n, 0);
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; i++) {
            
        }
    }

    // Ux = y (substituicao reversa)
    x.data.assign(n, 0);

    return 0;
}