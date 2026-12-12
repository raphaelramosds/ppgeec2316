#ifndef LU_H
#define LU_H

#include "matriz.h"

// Eliminacao de Gauss abaixo do pivo U(l_p, c_p); multiplicadores em L
// Complexidade de tempo: O(n^2)
void Gauss_eliminar(Matriz &U, Matriz &L, int n, int l_p, int c_p);

// Ly = b (substituicao direta)
// Complexidade de tempo: O(n^2)
void Subst_direta(const Matriz &L, const Matriz &b, Matriz &y, int n);

// Ux = y (substituicao reversa)
// Complexidade de tempo: O(n^2)
void Subst_reversa(const Matriz &U, const Matriz &y, Matriz &x, int n);

// A = L U (sem pivoteamento)
// Complexidade de tempo: O(n^3)
void LU_decompor(const Matriz &A, Matriz &L, Matriz &U, int n);

// Resolve Ax = b; devolve L, U e x
// Complexidade de tempo: O(n^3)
void LU_solver(const Matriz &A, const Matriz &b, Matriz &L, Matriz &U, Matriz &x, int n);

#endif
