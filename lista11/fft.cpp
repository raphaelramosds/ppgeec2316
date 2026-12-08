#include "fft.hpp"

#include <cmath>
#include <iostream>

// FFT recursiva sobre coeficientes complexos (CLRS, RECURSIVE-FFT)
// sinal = +1: DFT, com w_n = e^(2*pi*i/n)
// sinal = -1: DFT inversa (sem dividir por n), com w_n^(-1) = e^(-2*pi*i/n)
static std::vector<std::complex<double>> FFT_Recursive(const std::vector<std::complex<double>>& a, int sinal) {
    int n = a.size();

    // caso base: A(x) = a0, logo y0 = A(w_1^0) = a0
    if (n == 1)
        return a;

    const double pi = std::acos(-1.0);

    // w_n = e^(sinal*2*pi*i/n): raiz n-esima principal da unidade (ou sua inversa)
    std::complex<double> w_n = std::polar(1.0, sinal * 2.0 * pi / n);
    // w = w_n^k, comecando em k = 0
    std::complex<double> w = 1.0;

    // separa os coeficientes de indice par e de indice impar
    std::vector<std::complex<double>> a_par(n / 2), a_impar(n / 2);
    for (int j = 0; j < n / 2; j++) {
        a_par[j] = a[2 * j];
        a_impar[j] = a[2 * j + 1];
    }

    // y_par = DFT de a_par e y_impar = DFT de a_impar, ambas com n/2 pontos
    std::vector<std::complex<double>> y_par = FFT_Recursive(a_par, sinal);
    std::vector<std::complex<double>> y_impar = FFT_Recursive(a_impar, sinal);

    // combina as duas metades (operacao borboleta)
    std::vector<std::complex<double>> y(n);
    for (int k = 0; k < n / 2; k++) {
        // t = w_n^k * y_impar_k
        std::complex<double> t = w * y_impar[k];
        y[k] = y_par[k] + t;
        // NOTE: w_n^(k+n/2) = -w_n^k
        y[k + n / 2] = y_par[k] - t;
        w *= w_n;
    }

    return y;
}

std::vector<std::complex<double>> FFT_Compute(const std::vector<double>& a, int n) {
    // n eh potencia de 2 se tem um unico bit ligado
    if (n <= 0 || (n & (n - 1)) != 0) {
        std::cerr << "FFT: n = " << n << " nao eh potencia de 2\n";
        return {};
    }

    // coeficientes reais -> complexos
    std::vector<std::complex<double>> ac(a.begin(), a.begin() + n);

    return FFT_Recursive(ac, +1);
}

std::vector<std::complex<double>> FFT_Inverse(const std::vector<std::complex<double>>& y, int n) {
    // n eh potencia de 2 se tem um unico bit ligado
    if (n <= 0 || (n & (n - 1)) != 0) {
        std::cerr << "FFT: n = " << n << " nao eh potencia de 2\n";
        return {};
    }

    // FFT com w_n^(-1)
    std::vector<std::complex<double>> a = FFT_Recursive(
        std::vector<std::complex<double>>(y.begin(), y.begin() + n), -1);

    // divide por n
    for (int j = 0; j < n; j++)
        a[j] /= n;

    return a;
}
