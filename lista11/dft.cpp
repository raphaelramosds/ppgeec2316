#include "dft.hpp"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>

bool DFT_ParseConfig(const std::string& arquivo, int& n, std::vector<double>& a) {
    // arquivo de coeficientes no formato:
    // n
    // a0 a1 ... an-1
    std::ifstream arq(arquivo);
    if (!arq) {
        std::cerr << "Erro ao abrir " << arquivo << "\n";
        return false;
    }

    // n coeficientes (grau do polinomio <= n - 1)
    if (!(arq >> n) || n <= 0) {
        std::cerr << "Erro ao ler n\n";
        return false;
    }

    // A(x) = a0 + a1*x + ... + an-1*x^(n-1)
    a.assign(n, 0.0);
    for (int j = 0; j < n; j++)
        arq >> a[j];

    if (!arq) {
        std::cerr << "Erro ao ler coeficientes\n";
        return false;
    }

    return true;
}

std::vector<std::complex<double>> DFT_Compute(const std::vector<double>& a, int n) {
    const double pi = std::acos(-1.0);

    // y: representacao ponto-valor de A
    std::vector<std::complex<double>> y(n, 0.0);

    // y_k = sum_{j=0}^{n-1} a_j * w_n^(k*j), k = 0..n-1
    for (int k = 0; k < n; k++) {
        for (int j = 0; j < n; j++) {
            // w_n^(k*j) = e^(2*pi*i*k*j/n)
            // NOTE: (k*j) % n evita perda de precisao no angulo para k*j grande, pois w_n^n = 1
            double angulo = 2.0 * pi * ((long long)k * j % n) / n;
            y[k] += a[j] * std::polar(1.0, angulo);
        }
    }

    return y;
}

void DFT_Print(const std::vector<double>& a,
               const std::vector<std::complex<double>>& y, int n) {
    std::cout << std::fixed << std::setprecision(4);

    // coeficientes do polinomio
    std::cout << "a = [";
    for (int j = 0; j < n; j++)
        std::cout << a[j] << (j < n - 1 ? ", " : "");
    std::cout << "]\n";

    // DFT de a
    std::cout << "y = [";
    for (int k = 0; k < n; k++)
        std::cout << y[k].real() << (y[k].imag() < 0 ? " - " : " + ")
                  << std::abs(y[k].imag()) << "i" << (k < n - 1 ? ", " : "");
    std::cout << "]\n";
}
