#ifndef SIMPLEX_HPP
#define SIMPLEX_HPP

#include <vector>

#include "tableau.hpp"

// Resultado do simplex
enum class SimplexStatus { Otimo, Ilimitado, Inviavel, LimiteIteracoes };

// Aplica o simplex no tableau T, de dimensao (m + 1) x nt, atualizando T e base
// NOTE: Com algum b_i = 0 na base, a regra de Dantzig (escolher o menor b_i/a) pode ciclar, e o while nunca terminaria. Entao, para apos SIMPLEX_MAX_ITER iteracoes.
SimplexStatus Simplex_Solve(Matriz& T, int m, int nt, std::vector<int>& base);

// Imprime o tableau otimo T e, em seguida, os valores otimos de z e x1..xn
void Simplex_PrintOpt(const Matriz& T, int m, int n, int nt,
                      const std::vector<int>& base);

#endif
