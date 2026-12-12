#ifndef READ_INPUT_H
#define READ_INPUT_H

#include <iostream>
#include <fstream>
#include <string>

#include "matriz.h"

// le n, a matriz A (n x n) e o vetor b (n x 1) do arquivo
// formato: n, depois n linhas de A, depois uma linha com b
inline bool Read_input(const std::string &arquivo, int &n, Matriz &A, Matriz &b)
{
    std::ifstream arq(arquivo);
    int i, j;

    if (!arq)
    {
        std::cerr << "Erro ao abrir " << arquivo << "\n";
        return false;
    }

    // dimensao n da matriz quadrada
    if (!(arq >> n) || n <= 0)
    {
        std::cerr << "Erro ao ler dimensao da matriz quadrada de ordem n\n";
        return false;
    }

    // alocar A com n x n e b com n x 1
    A = Matriz(n, n);
    b = Matriz(n, 1);

    // ler entradas da matriz A
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (!(arq >> A(i, j)))
            {
                std::cerr << "Erro ao ler A(" << i << "," << j << ")\n";
                return false;
            }
        }
    }

    // ler coeficientes de b
    for (i = 0; i < n; i++)
    {
        if (!(arq >> b(i, 0)))
        {
            std::cerr << "Erro ao ler b(" << i << ")\n";
            return false;
        }
    }

    return true;
}

#endif
