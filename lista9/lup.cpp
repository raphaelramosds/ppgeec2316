#include "lup.h"

#include <cmath>
#include <utility>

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
