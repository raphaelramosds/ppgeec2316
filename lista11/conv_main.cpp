#include <cmath>
#include <iostream>
#include <vector>

#include "conv.hpp"

// tolerancia para considerar dois coeficientes iguais
const double CONV_EPS = 1e-9;

int main() {
    // A(x) = a0 + a1*x + ... e B(x) = b0 + b1*x + ..., lidos de conv.cfg
    int na, nb;
    std::vector<double> a, b;

    if (!Conv_ParseConfig("conv.cfg", na, a, nb, b))
        return 1;

    // C = A * B por coeficientes (convolucao) e por ponto-valor (FFT)
    int nc = na + nb - 1;
    std::vector<double> c_direct = Conv(a, na, b, nb);
    std::vector<double> c_fft = Conv_FFT(a, na, b, nb);

    // tamanhos de a, b e c
    std::cout << "na = " << na << "\nnb = " << nb << "\nn = " << nc << "\n\n";

    // imprime os dois produtos lado a lado
    Conv_Print(c_direct, c_fft, nc);

    // a FFT esta correta se todos os coeficientes coincidem
    bool ok = true;
    for (int k = 0; k < nc; k++)
        if (std::abs(c_direct[k] - c_fft[k]) > CONV_EPS)
            ok = false;

    std::cout << "\n" << (ok ? "FFT correta" : "FFT INCORRETA") << "\n";

    return ok ? 0 : 1;
}
