// Decomposicao LUP de A (PA = LU)
// ./LUP_main.out [arquivo.cfg]  (padrao: exemplo_pivot_nao_nulo.cfg)
//
// O pivoteamento parcial escolhe, em cada coluna, o maior |pivo|.
// Funciona para qualquer A nao singular e reduz o erro de arredondamento.

#include <iostream>

#include "lup.h"
#include "read_input.h"

int main(int argc, char *argv[])
{
    int n; // dimensao da matriz
    Matriz A, b, P, L, U;

    const char *arquivo = (argc > 1) ? argv[1] : "exemplo_pivot_nao_nulo.cfg";

    // b e lido mas nao usado
    if (!Read_input(arquivo, n, A, b))
        return 1;

    A.disp("A");

    if (!LUP_decompor(A, P, L, U, n))
    {
        std::cerr << "Matriz A singular\n";
        return 1;
    }

    P.disp("P");
    L.disp("L");
    U.disp("U");
    (P * A).disp("P*A");
    (L * U).disp("L*U");

    return 0;
}
