#include <iostream>
#include <vector>
#include <iomanip>

#include "tableau.hpp"

int main() {
    // m restricoes (equacoes)
    // n variaveis (x1, x2, ..., xn)
    int m, n;

    // max c = c1*x1 + c2*x2 + ... + cn*xn
    // s.a. Ax <= b
    // dimensoes reais sao definidas em Tableau_ParseConfig
    Matriz A(0, 0), b(0, 0), c(0, 0);

    if (!Tableau_ParseConfig("tableau.cfg", m, n, A, b, c))
        return 1;

    // numero de linhas e de colunas do tableau
    // preenchidos em Tableau_Build
    int mt, nt;

    // T: tableau
    std::vector<int> base;
    Matriz T = Tableau_Build(A, b, c, m, n, mt, nt, base);

    // imprime tableau
    for (int i = 0; i < mt; i++) {
        for (int j = 0; j < nt; j++) {
            std::cout << std::setw(8) << T(i, j);
        }
        std::cout << "\n";
    }


    return 0;
}
