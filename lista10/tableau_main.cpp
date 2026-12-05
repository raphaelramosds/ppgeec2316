#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <functional>
#include <iomanip>
#include <string>

class Matriz {
    int L, C;
    public:
    std::vector<double> data;
    Matriz(int l, int c) : L(l), C(c), data(l * c) {}
    double& operator()(int i, int j) { return data[i * C + j]; }
};


int main() {
    // arquivo de coeficientes problema.cfg no formato:
    // m
    // n
    // c0  c1  ... cn
    // a00 a01 ... a0n b0
    // a10 a11 ... a1n b1
    // ...
    // am0 am1 ... amn bm
    std::ifstream arq("problema.cfg");
    if (!arq) {
        std::cerr << "Erro ao abrir problema.cfg\n";
        return 1;
    }

    // m restricoes (equacoes)
    // n variaveis (x1, x2, ..., xn)
    int m, n;

    if (!(arq >> m >> n) || m <= 0 || n <= 0) {
        std::cerr << "Erro ao ler m e n\n";
        return 1;
    }

    // numero de linhas e de colunas do tableau
    int mt = m + 1;
    int nt = n + m + 1;

    // max c = c1*x1 + c2*x2 + ... + cn*xn
    // s.a. Ax <= b
    // T: tableau
    Matriz A(m, n), b(m, 1), c(n, 1), T(mt, nt);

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
        return 1;
    }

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
    std::vector<int> base(m);

    // coloca na base as variaveis de folga (n, n+1, ..., n+m-1)
    // NOTE: as variaveis de folga sao posicionadas a partir de n pq o array eh indexado desde o zero (0)
    for (int i = 0; i < m; i++) {
        base[i] = n + i;
    }

    // imprime tableau
    for (int i = 0; i < mt; i++) {
        for (int j = 0; j < nt; j++) {
            std::cout << std::setw(8) << T(i, j);
        }
        std::cout << "\n";
    }


    return 0;
}
