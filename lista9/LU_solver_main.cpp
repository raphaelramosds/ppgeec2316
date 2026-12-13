// Resolucao do sistema Ax = b por decomposicao LU
// ./LU_solver_main.out [arquivo.cfg]  (padrao: exemplo_pivot_nao_nulo.cfg)
//
// Limitacao: sem pivoteamento, um pivo nulo (ou muito pequeno) causa divisao
// por zero (nan) ou perda de precisao, mesmo que o sistema tenha solucao unica.
// Alternativas: pivoteamento parcial (PA = LU, trocando tambem as linhas de b)

#include "lu.h"
#include "read_input.h"

int main(int argc, char *argv[])
{
    int n; // dimensao da matriz
    Matriz A, b, L, U, x;

    const char *arquivo = (argc > 1) ? argv[1] : "exemplo_pivot_nao_nulo.cfg";

    if (!Read_input(arquivo, n, A, b))
        return 1;

    A.disp("A");
    b.disp("b");

    LU_solver(A, b, L, U, x, n);

    x.disp("x");

    return 0;
}
