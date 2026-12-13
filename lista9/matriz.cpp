#include "matriz.h"

#include <iostream>
#include <iomanip>
#include <stdexcept>

Matriz Matriz::operator*(const Matriz &B) const
{
    if (C != B.L)
        throw std::invalid_argument("dimensoes incompativeis no produto");

    Matriz R(L, B.C);
    int i, j, k;

    // ordem i-k-j: percorre B e R por linha (melhor uso de cache)
    for (i = 0; i < L; i++)
        for (k = 0; k < C; k++)
        {
            double A_ik = (*this)(i, k);
            for (j = 0; j < B.C; j++)
                R(i, j) += A_ik * B(k, j);
        }

    return R;
}

void Matriz::disp(const std::string &nome) const
{
    int i, j;

    if (!nome.empty())
        std::cout << nome << " =\n";

    for (i = 0; i < L; i++)
    {
        for (j = 0; j < C; j++)
            std::cout << " " << std::setw(12) << (*this)(i, j); // espaco evita colar numeros longos
        std::cout << "\n";
    }
}
