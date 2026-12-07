#include "simplex.hpp"

#include <iomanip>
#include <iostream>

// numero maximo de iteracoes do simplex
const int SIMPLEX_MAX_ITER = 1000;

SimplexStatus Simplex_Solve(Matriz& T, int m, int nt, std::vector<int>& base) {
    // tolerancia para comparacoes com zero
    const double eps = 1e-9;

    // base inicial (folgas) so eh viavel se b >= 0
    // NOTE: bi = T(i, nt - 1)
    for (int i = 1; i <= m; i++)
        if (T(i, nt - 1) < -eps)
            return SimplexStatus::Inviavel;

    // simplex, limitado a SIMPLEX_MAX_ITER iteracoes
    for (int iter = 0; iter < SIMPLEX_MAX_ITER; iter++) {
        // j_entra := coluna j em 0..nt-2 com T(0, j) mais negativo
        // NOTE: (nt-2) pq precisamos ignorar a coluna de b
        int j_entra = 0;
        for (int j = 1; j <= nt - 2; j++)
            if (T(0, j) < T(0, j_entra))
                j_entra = j;

        // se T(0, j_entra) >= -eps: encontramos o otimo
        if (T(0, j_entra) >= -eps)
            return SimplexStatus::Otimo;

        // i_sai := linha i em 1..m, com T(i, j_entra) > eps, que tem a menor razao T(i, nt-1) / T(i, j_entra)
        int i_sai = -1;
        double menor_razao = 0;
        for (int i = 1; i <= m; i++) {
            if (T(i, j_entra) > eps) {
                double razao = T(i, nt - 1) / T(i, j_entra);
                if (i_sai == -1 || razao < menor_razao) {
                    i_sai = i;
                    menor_razao = razao;
                }
            }
        }

        // se nao existe i_sai, o problema eh ilimitado
        if (i_sai == -1)
            return SimplexStatus::Ilimitado;

        // base[i_sai - 1] = j_entra
        base[i_sai - 1] = j_entra;

        // pivo = T(i_sai, j_entra)
        double pivo = T(i_sai, j_entra);

        // linha i_sai /= pivo
        for (int j = 0; j < nt; j++)
            T(i_sai, j) /= pivo;

        // para cada linha r != i_sai (r = 0..m):
        //     linha r -= T(r, j_entra) * linha i_sai
        for (int r = 0; r <= m; r++) {
            if (r == i_sai)
                continue;
            double fator = T(r, j_entra);
            for (int j = 0; j < nt; j++)
                T(r, j) -= fator * T(i_sai, j);
        }
    }

    return SimplexStatus::LimiteIteracoes;
}

void Simplex_PrintOpt(const Matriz& T, int m, int n, int nt,
                      const std::vector<int>& base) {
    // z: valor otimo
    // z = T(0, nt-1)
    double z = T(0, nt - 1);

    // x: variaveis x1..xn seguidas das folgas
    // x[base[i]] = T(i+1, nt-1), i = 0..m-1; demais x = 0
    // NOTE: x inclui as folgas (indices n..n+m-1)
    std::vector<double> x(n + m, 0.0);
    for (int i = 0; i < m; i++)
        x[base[i]] = T(i + 1, nt - 1);

    std::cout << std::fixed << std::setprecision(4);

    // tableau otimo
    std::cout << "Tableau otimo:\n";
    std::cout << "\n";
    Tableau_Print(T, m, n, nt, base);
    std::cout << "\n";

    std::cout << "z = " << z << "\n";
    for (int j = 0; j < n; j++)
        std::cout << "x" << j + 1 << " = " << x[j] << "\n";
}
