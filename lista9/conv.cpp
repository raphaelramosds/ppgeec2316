#include "conv.hpp"

#include <algorithm>
#include <cmath>
#include <complex>
#include <fstream>
#include <iomanip>
#include <iostream>

#include "fft.hpp"

bool Conv_ParseConfig(const std::string& arquivo, int& na, std::vector<double>& a,
                      int& nb, std::vector<double>& b) {
    // arquivo no formato:
    // na
    // a0 a1 ... ana-1
    // nb
    // b0 b1 ... bnb-1
    std::ifstream arq(arquivo);
    if (!arq) {
        std::cerr << "Erro ao abrir " << arquivo << "\n";
        return false;
    }

    // A(x) = a0 + a1*x + ... + ana-1*x^(na-1)
    if (!(arq >> na) || na <= 0) {
        std::cerr << "Erro ao ler na\n";
        return false;
    }
    a.assign(na, 0.0);
    for (int j = 0; j < na; j++)
        arq >> a[j];

    // B(x) = b0 + b1*x + ... + bnb-1*x^(nb-1)
    if (!(arq >> nb) || nb <= 0) {
        std::cerr << "Erro ao ler nb\n";
        return false;
    }
    b.assign(nb, 0.0);
    for (int j = 0; j < nb; j++)
        arq >> b[j];

    if (!arq) {
        std::cerr << "Erro ao ler coeficientes\n";
        return false;
    }

    return true;
}

std::vector<double> Conv_Direct(const std::vector<double>& a, int na,
                                const std::vector<double>& b, int nb) {
    // C tem grau (na - 1) + (nb - 1), logo na + nb - 1 coeficientes
    std::vector<double> c(na + nb - 1, 0.0);

    // a_i * x^i * b_j * x^j contribui para o coeficiente de x^(i+j)
    for (int i = 0; i < na; i++)
        for (int j = 0; j < nb; j++)
            c[i + j] += a[i] * b[j];

    return c;
}

std::vector<double> Conv_FFT(const std::vector<double>& a, int na,
                             const std::vector<double>& b, int nb) {
    int nc = na + nb - 1;

    // n: menor potencia de 2 >= nc
    int n = 1;
    while (n < nc)
        n *= 2;

    // completa a e b com zeros ate n coeficientes
    // NOTE: os coeficientes extras sao nulos, entao A e B nao mudam; so passam a ser avaliados em n pontos
    std::vector<double> a_n(n, 0.0), b_n(n, 0.0);
    std::copy_n(a.begin(), na, a_n.begin());
    std::copy_n(b.begin(), nb, b_n.begin());

    // avaliacao: A e B nas n raizes n-esimas da unidade
    std::vector<std::complex<double>> y_a = FFT_Compute(a_n, n);
    std::vector<std::complex<double>> y_b = FFT_Compute(b_n, n);

    // multiplicacao ponto a ponto: C(w_n^k) = A(w_n^k) * B(w_n^k)
    std::vector<std::complex<double>> y_c(n);
    for (int k = 0; k < n; k++)
        y_c[k] = y_a[k] * y_b[k];

    // interpolacao: coeficientes de C a partir dos n pontos
    std::vector<std::complex<double>> c_n = FFT_Inverse(y_c, n);

    // C tem coeficientes reais; a parte imaginaria eh so erro de arredondamento
    std::vector<double> c(nc);
    for (int k = 0; k < nc; k++)
        c[k] = c_n[k].real();

    return c;
}

void Conv_Print(const std::vector<double>& c_direct,
                const std::vector<double>& c_fft, int nc) {
    // cabecalho: k, c_k por coeficientes, c_k por FFT, |diferenca|
    std::cout << std::setw(4) << "k"
              << std::setw(14) << "direto" << std::setw(14) << "FFT"
              << std::setw(14) << "|diferenca|" << "\n";

    // linhas 0..nc-1: coeficiente de x^k pelos dois metodos
    for (int k = 0; k < nc; k++) {
        std::cout << std::setw(4) << k
                  << std::fixed << std::setprecision(4)
                  << std::setw(14) << c_direct[k] << std::setw(14) << c_fft[k]
                  << std::scientific << std::setprecision(2)
                  << std::setw(14) << std::abs(c_direct[k] - c_fft[k])
                  << std::defaultfloat << "\n";
    }
}
