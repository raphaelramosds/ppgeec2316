#ifndef CONV_HPP
#define CONV_HPP

#include <string>
#include <vector>

// Interpreta o arquivo com dois polinomios no formato:
//
// na
// a0 a1 ... ana-1
// nb
// b0 b1 ... bnb-1
// EOF
//
// que descreve A(x) = a0 + a1*x + ... + ana-1*x^(na-1)
//          e  B(x) = b0 + b1*x + ... + bnb-1*x^(nb-1)
bool Conv_ParseConfig(const std::string& arquivo, int& na, std::vector<double>& a,
                      int& nb, std::vector<double>& b);

// Multiplica A e B na representacao por coeficientes: C = A * B eh a convolucao de a e b
//
// c_k = sum_{j=0}^{k} a_j * b_(k-j), k = 0..na+nb-2
//
// Retorna: os na + nb - 1 coeficientes de C, em O(na * nb)
std::vector<double> Conv_Direct(const std::vector<double>& a, int na,
                                const std::vector<double>& b, int nb);

// Multiplica A e B pela representacao ponto-valor:
//
// 1. completa a e b com zeros ate n = menor potencia de 2 >= na + nb - 1
// 2. avalia:     y_a = FFT(a), y_b = FFT(b)                  O(n lg n)
// 3. multiplica: y_c_k = y_a_k * y_b_k, k = 0..n-1           O(n)
// 4. interpola:  c = FFT^(-1)(y_c)                           O(n lg n)
//
// NOTE: n >= na + nb - 1 pontos sao necessarios pq C tem grau na + nb - 2
// Retorna: os na + nb - 1 coeficientes de C
std::vector<double> Conv_FFT(const std::vector<double>& a, int na,
                             const std::vector<double>& b, int nb);

// Imprime os coeficientes de C pelos dois metodos, lado a lado, e a diferenca entre eles
void Conv_Print(const std::vector<double>& c_direct,
                const std::vector<double>& c_fft, int nc);

#endif
