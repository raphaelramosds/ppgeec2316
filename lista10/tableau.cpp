#include "tableau.hpp"

#include <algorithm>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>

bool Tableau_ParseConfig(const std::string& arquivo, int& m, int& n,
                         Matriz& A, Matriz& b, Matriz& c) {
    // arquivo de coeficientes no formato:
    // m
    // n
    // c0  c1  ... cn
    // a00 a01 ... a0n b0
    // a10 a11 ... a1n b1
    // ...
    // am0 am1 ... amn bm
    std::ifstream arq(arquivo);
    if (!arq) {
        std::cerr << "Erro ao abrir " << arquivo << "\n";
        return false;
    }

    // m restricoes (equacoes)
    // n variaveis (x1, x2, ..., xn)
    if (!(arq >> m >> n) || m <= 0 || n <= 0) {
        std::cerr << "Erro ao ler m e n\n";
        return false;
    }

    // max c = c1*x1 + c2*x2 + ... + cn*xn
    // s.a. Ax <= b
    A = Matriz(m, n);
    b = Matriz(m, 1);
    c = Matriz(n, 1);

    // n coeficientes da funcao custo
    for (int j = 0; j < n; j++)
        arq >> c(j, 0);

    // m equacoes
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            // aij
            arq >> A(i, j);
        // bi
        arq >> b(i, 0);
    }

    if (!arq) {
        std::cerr << "Erro ao ler coeficientes\n";
        return false;
    }

    return true;
}

Matriz Tableau_Build(const Matriz& A, const Matriz& b, const Matriz& c,
                     int m, int n, int& mt, int& nt, std::vector<int>& base) {
    // numero de linhas e de colunas do tableau
    mt = m + 1;
    nt = n + m + 1;

    // T: tableau
    Matriz T(mt, nt);

    // montar tableau
    std::fill(T.data.begin(), T.data.end(), 0.0);

    // linha objetivo: -c transposto
    std::transform(c.data.begin(), c.data.end(), T.data.begin(), std::negate<double>());

    // preenche A e Im (identidade) no tableau
    for (int i = 0; i < m; i++) {
        // copia n elementos da linha i de A para a linha (i + 1) de T
        // NOTE: nt * (i + 1) porque precisamos ignorar a primeira linha do tableau
        std::copy_n(A.data.begin() + i * n, n, T.data.begin() + nt * (i + 1));
        T(i + 1, n + i) = 1;       // identidade (variaveis de folga)
        T(i + 1, n + m) = b(i, 0); // lado direito
    }

    // a dimensao do tableau eh: (m + 1) x (m + n + 1)
    // o numero de variaveis possiveis que pode entrar na base eh (m + n)
    // x0, x1, ..., xn-1, s0, s1, ..., sm-1
    // a base so pode ter m variaveis
    base.assign(m, 0);

    // coloca na base as variaveis de folga (n, n+1, ..., n+m-1)
    // NOTE: as variaveis de folga sao posicionadas a partir de n pq o array eh indexado desde o zero (0)
    for (int i = 0; i < m; i++) {
        base[i] = n + i;
    }

    return T;
}

void Tableau_Print(const Matriz& T, int m, int n, int nt,
                   const std::vector<int>& base) {
    // nome da coluna j: x1..xn, depois folgas s1..sm
    auto nome = [n](int j) {
        return j < n ? "x" + std::to_string(j + 1) : "s" + std::to_string(j - n + 1);
    };

    // cabecalho: base, x1..xn, s1..sm, b
    std::cout << std::fixed << std::setprecision(4);
    std::cout << std::setw(6) << "base";
    for (int j = 0; j < nt - 1; j++)
        std::cout << std::setw(10) << nome(j);
    std::cout << std::setw(10) << "b" << "\n";

    // linhas 0..m: z, depois as variaveis da base
    for (int i = 0; i <= m; i++) {
        std::cout << std::setw(6) << (i == 0 ? "z" : nome(base[i - 1]));
        for (int j = 0; j < nt; j++)
            std::cout << std::setw(10) << T(i, j);
        std::cout << "\n";
    }
}
