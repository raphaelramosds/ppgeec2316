// Resolucao do sistema Ax = b por decomposicao LU
// ./LU_solver_main.out
//
// Limitacao: sem pivoteamento, um pivo nulo (ou muito pequeno) causa divisao
// por zero (nan) ou perda de precisao, mesmo que o sistema tenha solucao unica.
// Alternativas: pivoteamento parcial (PA = LU, trocando tambem as linhas de b)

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
    int n; // dimensao da matriz
    int i, k;
    Matriz A, b, L, U, y, x;
    double x_temp;

    if (!Read_input("input.cfg", n, A, b))
        return 1;

    // Decomposicao LU da matriz A
    LU_decompor(A, L, U, n);

    // Ly = b (substituicao direta)
    y = Matriz(n, 1);
    for (i = 0; i < n; i++)
    {
        y(i, 0) = b(i, 0);
        // inspecionar metade inferior (<) de L
        for (k = 0; k < i; k++)
            y(i, 0) -= L(i, k) * y(k, 0);
    }

    // Ux = y (substituicao reversa)
    x = Matriz(n, 1);
    x(n - 1, 0) = y(n - 1, 0) / U(n - 1, n - 1);
    for (i = n - 2; i >= 0; i--)
    {
        k = n - 1;
        x_temp = y(i, 0);

        // inspecionar metade superior (>) de U
        while (k > i)
        {
            x_temp -= U(i, k) * x(k, 0);
            k--;
        }

        x(i, 0) = x_temp / U(i, i);
    }

    x.disp("x");

    return 0;
}