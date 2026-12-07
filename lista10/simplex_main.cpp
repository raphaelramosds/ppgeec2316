#include <iostream>
#include <vector>

#include "simplex.hpp"

int main() {
    // m restricoes (equacoes)
    // n variaveis (x1, x2, ..., xn)
    int m, n;

    // max c = c1*x1 + c2*x2 + ... + cn*xn
    // s.a. Ax <= b
    Matriz A, b, c;

    if (!Tableau_ParseConfig("tableau.cfg", m, n, A, b, c))
        return 1;

    // numero de linhas e de colunas do tableau
    int mt, nt;

    // T: tableau
    std::vector<int> base;
    Matriz T = Tableau_Build(A, b, c, m, n, mt, nt, base);

    // simplex
    SimplexStatus status = Simplex_Solve(T, m, nt, base);
    if (status == SimplexStatus::Ilimitado) {
        std::cout << "Problema ilimitado\n";
        return 0;
    }
    if (status == SimplexStatus::Inviavel) {
        std::cout << "Base inicial inviavel (algum b < 0)\n";
        return 0;
    }
    if (status == SimplexStatus::LimiteIteracoes) {
        std::cout << "Limite de iteracoes atingido\n";
        return 0;
    }

    Simplex_PrintOpt(T, m, n, nt, base);

    return 0;
}
