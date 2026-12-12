#ifndef LU_H
#define LU_H

#include "matriz.h"

// A = L U (sem pivoteamento)
// Complexidade de tempo: O(n^3)
void LU_decompor(const Matriz &A, Matriz &L, Matriz &U, int n);

// Resolve Ax = b; devolve L, U e x
// Complexidade de tempo: O(n^3)
void LU_solver(const Matriz &A, const Matriz &b, Matriz &L, Matriz &U, Matriz &x, int n);

#endif
