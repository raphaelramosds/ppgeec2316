#ifndef LUP_H
#define LUP_H

#include "lu.h"

// tolerancia para considerar um pivo nulo
const double LUP_EPS = 1e-12;

// PA = L U (pivoteamento parcial)
// Retorna false se A for singular
// Complexidade de tempo: O(n^3)
bool LUP_decompor(const Matriz &A, Matriz &P, Matriz &L, Matriz &U, int n);

// Resolve Ax = b via PA = LU; devolve P, L, U e x
// Retorna false se A for singular
// Complexidade de tempo: O(n^3)
bool LUP_solver(const Matriz &A, const Matriz &b, Matriz &P, Matriz &L, Matriz &U, Matriz &x, int n);

#endif
