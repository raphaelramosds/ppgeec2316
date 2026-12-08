#ifndef DFT_HPP
#define DFT_HPP

#include <complex>
#include <string>
#include <vector>

// Interpreta o arquivo de coeficientes no formato:
//
// n
// a0 a1 ... an-1
// EOF
//
// que descreve o polinomio de grau limitado por n:
//
// A(x) = a0 + a1*x + a2*x^2 + ... + an-1*x^(n-1)
bool DFT_ParseConfig(const std::string& arquivo, int& n, std::vector<double>& a);

// Calcula a DFT do vetor de coeficientes a, isto eh, avalia A(x) nas n raizes
// n-esimas complexas da unidade w_n^k, k = 0..n-1, com w_n = e^(2*pi*i/n):
//
// y_k = A(w_n^k) = sum_{j=0}^{n-1} a_j * w_n^(k*j)
//
// Retorna: vetor y = (y0, y1, ..., yn-1) (representacao ponto-valor)
std::vector<std::complex<double>> DFT_Compute(const std::vector<double>& a, int n);

// Imprime os coeficientes a0..an-1 e, em seguida, os pares (w_n^k, y_k)
void DFT_Print(const std::vector<double>& a,
               const std::vector<std::complex<double>>& y, int n);

#endif
