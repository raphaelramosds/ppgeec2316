#ifndef FFT_HPP
#define FFT_HPP

#include <complex>
#include <vector>

// Calcula a DFT do vetor de coeficientes a pela FFT recursiva (divisao e conquista):
//
// A(x)     = A_par(x^2) + x * A_impar(x^2)
// A_par    = a0 + a2*x + a4*x^2 + ... + an-2*x^(n/2-1)
// A_impar  = a1 + a3*x + a5*x^2 + ... + an-1*x^(n/2-1)
//
// e, pelo lema da divisao pela metade, (w_n^k)^2 = w_(n/2)^k. Logo, para k = 0..n/2-1:
//
// y_k       = y_par_k + w_n^k * y_impar_k
// y_(k+n/2) = y_par_k - w_n^k * y_impar_k
//
// Mesma convencao da DFT: w_n = e^(2*pi*i/n)
// NOTE: n precisa ser potencia de 2; caso contrario, retorna um vetor vazio
// Retorna: vetor y = (y0, y1, ..., yn-1) (representacao ponto-valor)
std::vector<std::complex<double>> FFT_Compute(const std::vector<double>& a, int n);

// Calcula a DFT inversa pela FFT, voltando da representacao ponto-valor para coeficientes:
//
// a_j = (1/n) * sum_{k=0}^{n-1} y_k * w_n^(-k*j)
//
// isto eh, a mesma FFT com w_n trocado por w_n^(-1) e o resultado dividido por n
// NOTE: n precisa ser potencia de 2; caso contrario, retorna um vetor vazio
// Retorna: vetor a = (a0, a1, ..., an-1) (coeficientes)
std::vector<std::complex<double>> FFT_Inverse(const std::vector<std::complex<double>>& y, int n);

#endif
