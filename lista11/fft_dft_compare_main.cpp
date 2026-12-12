#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

#include "dft.hpp"
#include "fft.hpp"

int main() {
    using relogio = std::chrono::steady_clock;

    // cabecalho: n, tempo DFT, tempo FFT
    std::cout << std::left << std::setw(8) << "n"
              << std::setw(14) << "DFT (ms)" << std::setw(14) << "FFT (ms)" << "\n";

    // n = 4096, 8192, ..., 65536
    for (int n = 4096; n <= 65536; n *= 2) {
        // A(x) = a0 + a1*x + ... + an-1*x^(n-1), coeficientes aleatorios em [0, 1]
        std::vector<double> a(n);
        for (int j = 0; j < n; j++)
            a[j] = (double)rand() / RAND_MAX;

        // tempo da DFT, O(n^2)
        auto inicio = relogio::now();
        DFT_Compute(a, n);
        double t_dft = std::chrono::duration<double, std::milli>(relogio::now() - inicio).count();

        // tempo da FFT, O(n lg n)
        inicio = relogio::now();
        FFT_Compute(a, n);
        double t_fft = std::chrono::duration<double, std::milli>(relogio::now() - inicio).count();

        std::cout << std::setw(8) << n << std::fixed << std::setprecision(4)
                  << std::setw(14) << t_dft << std::setw(14) << t_fft << "\n";
    }

    return 0;
}
