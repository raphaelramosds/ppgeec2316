#ifndef TABLEAU_HPP
#define TABLEAU_HPP

#include <string>
#include <vector>

class Matriz {
    int L, C;
    public:
    std::vector<double> data;
    Matriz(int l, int c) : L(l), C(c), data(l * c) {}
    double& operator()(int i, int j) { return data[i * C + j]; }
    double operator()(int i, int j) const { return data[i * C + j]; }
};

// Interpreta o arquivo de coeficientes no formato:
// m
// n
// c0  c1  ... cn
// a00 a01 ... a0n b0
// a10 a11 ... a1n b1
// ...
// am0 am1 ... amn bm
// EOF
bool Tableau_ParseConfig(const std::string& arquivo, int& m, int& n,
                         Matriz& A, Matriz& b, Matriz& c);


// Monta o tableau inicial T, de dimensao (m + 1) x (m + n + 1), e preenche base com as variaveis de folga
// mt e nt recebem o numero de linhas e de colunas do tableau
// max c = c1*x1 + c2*x2 + ... + cn*xn
// s.a. Ax <= b
Matriz Tableau_Build(const Matriz& A, const Matriz& b, const Matriz& c,
                     int m, int n, int& mt, int& nt, std::vector<int>& base);

#endif
