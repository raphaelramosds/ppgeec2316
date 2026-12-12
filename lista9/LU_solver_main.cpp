// Resolucao do sistema Ax = b por decomposicao LU
// ./LU_solver_main.out
//
// Limitacao: sem pivoteamento, um pivo nulo (ou muito pequeno) causa divisao
// por zero (nan) ou perda de precisao, mesmo que o sistema tenha solucao unica.
// Alternativas: pivoteamento parcial (PA = LU, trocando tambem as linhas de b)

#include "lu.h"
#include "read_input.h"

int main()
{
    int n; // dimensao da matriz
    Matriz A, b, L, U, x;

    if (!Read_input("input.cfg", n, A, b))
        return 1;

    LU_solver(A, b, L, U, x, n);

    x.disp("x");

    return 0;
}
