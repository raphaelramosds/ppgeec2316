#ifndef SIMPLEX_HPP
#define SIMPLEX_HPP

#include <vector>

#include "tableau.hpp"

// Aplica o simplex no tableau T, de dimensao (m + 1) x nt, atualizando T e base
// retorna false se o problema for ilimitado
bool Simplex_Solve(Matriz& T, int m, int nt, std::vector<int>& base);

// Le a solucao do tableau otimo T e imprime os valores otimos de z e x1..xn
void Simplex_PrintOpt(const Matriz& T, int m, int n, int nt,
                      const std::vector<int>& base);

#endif
