#ifndef MATRIZ_H
#define MATRIZ_H

#include <string>
#include <vector>

class Matriz
{
    int L, C;

public:
    std::vector<double> data;
    Matriz() : L(0), C(0) {} // matriz vazia; dimensoes definidas depois
    Matriz(int l, int c) : L(l), C(c), data(l * c) {}
    double &operator()(int i, int j) { return data[i * C + j]; }
    double operator()(int i, int j) const { return data[i * C + j]; }

    // produto matricial: (L x C) * (C x B.C)
    Matriz operator*(const Matriz &B) const;

    // imprime a matriz, com nome opcional
    void disp(const std::string &nome = "") const;
};

#endif
