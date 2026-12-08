#include <complex>
#include <iostream>
#include <vector>

#include "dft.hpp"
#include "fft.hpp"

int main() {
    // n coeficientes do polinomio
    int n;

    // A(x) = a0 + a1*x + ... + an-1*x^(n-1)
    std::vector<double> a;

    if (!DFT_ParseConfig("dft.cfg", n, a))
        return 1;

    // y: DFT de a calculada pela FFT
    std::vector<std::complex<double>> y = FFT_Compute(a, n);
    if (y.empty())
        return 1;

    // imprime coeficientes e representacao ponto-valor
    DFT_Print(a, y, n);

    return 0;
}
