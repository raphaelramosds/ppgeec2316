#include "lu.h"

#include <cmath>
#include <utility>

// Eliminacao de Gauss (sem pivoteamento)
// Complexidade de tempo: O(n^2)
static void Gauss_eliminar(Matriz &U, Matriz &L, int n, int l_p, int c_p)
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

// Ly = b (substituicao direta)
// Complexidade de tempo: O(n^2)
static void Subst_direta(const Matriz &L, const Matriz &b, Matriz &y, int n)
{
    int i, k;

    y = Matriz(n, 1);
    for (i = 0; i < n; i++)
    {
        y(i, 0) = b(i, 0);
        // inspecionar metade inferior (<) de L
        for (k = 0; k < i; k++)
            y(i, 0) -= L(i, k) * y(k, 0);
    }
}

// Ux = y (substituicao reversa)
// Complexidade de tempo: O(n^2)
static void Subst_reversa(const Matriz &U, const Matriz &y, Matriz &x, int n)
{
    int i, k;
    double x_temp;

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
}

// Resolve Ax = b; devolve L, U e x
// Complexidade de tempo: O(n^3)
void LU_solver(const Matriz &A, const Matriz &b, Matriz &L, Matriz &U, Matriz &x, int n)
{
    Matriz y;

    LU_decompor(A, L, U, n);
    Subst_direta(L, b, y, n);
    Subst_reversa(U, y, x, n);
}

// PA = L U (pivoteamento parcial)
// Complexidade de tempo: O(n^3)
bool LUP_decompor(const Matriz &A, Matriz &P, Matriz &L, Matriz &U, int n)
{
    int i, l, k, p;

    U = A;

    // L e P comecam como identidade
    L = Matriz(n, n);
    P = Matriz(n, n);
    for (i = 0; i < n; i++)
    {
        L(i, i) = 1.0;
        P(i, i) = 1.0;
    }

    for (i = 0; i < n; i++)
    {
        // pivo: maior |U(l, i)| com l >= i
        p = i;
        for (l = i + 1; l < n; l++)
            // NOTE: i fixo (coluna)
            if (std::fabs(U(l, i)) > std::fabs(U(p, i)))
                p = l;

        // coluna sem pivo nao nulo: A singular
        if (std::fabs(U(p, i)) < LUP_EPS)
            return false;

        // trocar linhas i e p (em L, so os multiplicadores ja calculados)
        if (p != i)
        {
            for (k = 0; k < n; k++)
            {
                std::swap(U(i, k), U(p, k));
                std::swap(P(i, k), P(p, k));
            }
            for (k = 0; k < i; k++)
                std::swap(L(i, k), L(p, k));
        }

        Gauss_eliminar(U, L, n, i, i);
    }

    return true;
}

// Resolve Ax = b via PA = LU; devolve P, L, U e x
// Complexidade de tempo: O(n^3)
bool LUP_solver(const Matriz &A, const Matriz &b, Matriz &P, Matriz &L, Matriz &U, Matriz &x, int n)
{
    Matriz y;

    if (!LUP_decompor(A, P, L, U, n))
        return false;

    // LUx = Pb
    Subst_direta(L, P * b, y, n);
    Subst_reversa(U, y, x, n);

    return true;
}
