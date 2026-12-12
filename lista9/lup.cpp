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

        // o maior candidato a pivor eh muito proximo de zero: A singular
        if (std::fabs(U(p, i)) < LUP_EPS)
            return false;

        if (p != i)
        {
            // trocar linhas i e p das matrizes U e P
            // NOTE: a troca eh feita em U (matriz A) para posicionar corretamente o pivo
            // NOTE: a troca eh feita em P (identidade) para registrar qual troca foi feita
            for (k = 0; k < n; k++)
            {
                std::swap(U(i, k), U(p, k));
                std::swap(P(i, k), P(p, k));
            }

            // trocar linhas i e p da matriz L
            // NOTE: nao troca a coluna i do pivo (k=0,...,i-1)
            // POR QUE? para manter a propriedade da matriz L (triangular com 1 na diagonal)
            // CONSEQUENCIA: no final da decomposicao, L*U = P*A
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
