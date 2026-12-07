#ifndef TABLEAU_HPP
#define TABLEAU_HPP

#include <string>
#include <vector>

class Matriz {
    int L, C;
    public:
    std::vector<double> data;
    Matriz() : L(0), C(0) {} // matriz vazia; dimensoes definidas depois
    Matriz(int l, int c) : L(l), C(c), data(l * c) {}
    double& operator()(int i, int j) { return data[i * C + j]; }
    double operator()(int i, int j) const { return data[i * C + j]; }
};


// Interpreta o arquivo de coeficientes no formato:
//
// m
// n
// c0  c1  ... cn
// a00 a01 ... a0n b0
// a10 a11 ... a1n b1
// ...
// am0 am1 ... amn bm
// EOF
//
// que descreve o problema de programacao linear na forma padrao:
//
// max c = c1*x1 + c2*x2 + ... + cn*xn
// s.a. Ax <= b
bool Tableau_ParseConfig(const std::string& arquivo, int& m, int& n,
                         Matriz& A, Matriz& b, Matriz& c);


// Constroi o tableau inicial T do problema de programacao linear na forma padrao
// Retorna: matriz do tableau, a base com as variaveis de folga e as dimensoes (mt, nt) do tableau
Matriz Tableau_Build(const Matriz& A, const Matriz& b, const Matriz& c,
                     int m, int n, int& mt, int& nt, std::vector<int>& base);

// Imprime o tableau T com cabecalhos: base, x1..xn, s1..sm, b
// A linha 0 eh rotulada z; as demais, pela variavel da base
void Tableau_Print(const Matriz& T, int m, int n, int nt,
                   const std::vector<int>& base);

#endif
