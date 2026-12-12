# PPGEEC2316 — Análise e Projeto de Algoritmos

Resoluções das listas de exercícios da disciplina, com implementações próprias e experimentos numéricos baseados no livro *Introduction to Algorithms* (Cormen et al.). As listas 1 a 3 foram feitas em Python (com notebooks Jupyter), as listas 4 a 8 em C e as listas 9 a 11 em C++.

| Lista | Questões | Tema | Linguagem |
|-------|----------|------|-----------|
| [Lista 1](#lista-1--fundamentos-e-ordenação) | 1–3 | Corretude, modelo RAM, insertion sort × merge sort | Python |
| [Lista 2](#lista-2--divisão-e-conquista-e-recorrências) | 4–6 | Strassen, recorrências, balanceamento de carga | Python |
| [Lista 3](#lista-3--heaps-quicksort-e-ordenação-linear) | 7–9 | Fila de prioridade (aplicada ao Fast Marching Method), quicksort, radix/counting sort | Python |
| [Lista 4](#lista-4--estatísticas-de-ordem) | 10–12 | Seleção, mínimo e máximo, mediana ponderada | C |
| [Lista 5](#lista-5--estruturas-de-dados-e-tabelas-hash) | 13–15 | Array, lista encadeada, rubro-negra, tabelas hash | C |
| [Lista 6](#lista-6--grafos) | 16–18 | Ordenação topológica, MST (Kruskal/Prim), Dijkstra | C |
| [Lista 7](#lista-7--paralelismo-com-openmp) | 19–21 | Paralelismo com OpenMP e análise com PaScal Analyzer | C + OpenMP |
| [Lista 8](#lista-8--algoritmos-online-e-cache) | 22–24 | Mover para a frente, LRU × oráculo, marcação aleatória com traço de memória | C |
| [Lista 9](#lista-9--sistemas-lineares-lu-e-lup) | 25–27 | Substituição direta e reversa, decomposição LUP, inversa de matriz | C++ |
| [Lista 10](#lista-10--programação-linear-e-simplex) | 28–30 | Tableau, método simplex e solução do dual | C++ |
| [Lista 11](#lista-11--dft-e-fft) | 31–33 | DFT, FFT e multiplicação de polinômios | C++ |

---

## [![lista1](https://img.shields.io/badge/Jupyter-F37626?logo=jupyter&logoColor=white)](lista1/) Lista 1 — Fundamentos e ordenação

Experimentos em [`lista1/Lista1-Experimentos.ipynb`](lista1/Lista1-Experimentos.ipynb).

- **Q1.** Pseudocódigo da busca linear e prova de corretude por invariante de laço (Exercício 2.1-3).
- **Q2.** Insertion sort anotado para contar operações no modelo RAM e comparação com o tempo medido em uma máquina real.
- **Q3.** Insertion sort × merge sort no melhor caso, no pior caso e no caso médio, buscando o ponto de cruzamento entre os dois.

| Arquivo | Conteúdo |
|---------|----------|
| `sorting.py` | `insertion_sort`, `merge_sort` |
| `ram.py` | `insertion_sort_ram`: insertion sort que conta as operações do modelo RAM |

## [![lista2](https://img.shields.io/badge/Jupyter-F37626?logo=jupyter&logoColor=white)](lista2/) Lista 2 — Divisão e conquista e recorrências

Experimentos em [`lista2/Lista2-Experimentos.ipynb`](lista2/Lista2-Experimentos.ipynb).

- **Q4.** Multiplicação de matrizes: algoritmo convencional, recursivo e de Strassen (com corte de recursão), mostrando quando Strassen fica mais rápido.
- **Q5.** Resolução da recorrência de um algoritmo recursivo e comparação com o tempo medido.
- **Q6.** Balanceamento de carga com *n* tarefas e *k* trabalhadores: efeito de embaralhar aleatoriamente a entrada sobre a carga máxima.

| Arquivo | Conteúdo |
|---------|----------|
| `multm.py` | `multm_iterativo`, `multm_recursivo`, `multm_strassen` (corte padrão = 64) |
| `multm_helpers.py` | Funções auxiliares: dividir em submatrizes, somar e subtrair matrizes |
| `buscalinear.py` | Busca linear recursiva (usada na análise de recorrência) |
| `trabalhadores.py` | `permutar` (Fisher–Yates) e `distribuir` (simula os trabalhadores com `sleep`) |

## [![lista3](https://img.shields.io/badge/Jupyter-F37626?logo=jupyter&logoColor=white)](lista3/) Lista 3 — Heaps, quicksort e ordenação linear

Experimentos em [`lista3/Lista3-Experimentos.ipynb`](lista3/Lista3-Experimentos.ipynb).

- **Q7.** Fila de prioridade mínima (seção 6.5 do Cormen), aplicada ao **Fast Marching Method** para resolver a equação Eikonal em uma malha 2D. A versão com heap é comparada com a versão ingênua.
- **Q8.** Quicksort determinístico × quicksort aleatório: em quais entradas cada um é mais vantajoso.
- **Q9.** Radix sort (com counting sort como sub-rotina) × counting sort sozinho.

| Arquivo | Conteúdo |
|---------|----------|
| `mpqueue.py` | `MinPriorityQueue` (insert, extract-min, decrease-key) |
| `fmm.py` / `fmm_pqueue.py` | Fast Marching Method sem heap e com heap |
| `fmm_helper.py` | Função auxiliar para executar e cronometrar o FMM |
| `qsort.py` | `quick_sort`, `quick_sort_random` |
| `counting.py`, `radix.py` | Counting sort (versão normal e ingênua) e radix sort |
| `FastMarchingMethod.md` | Explicação didática do FMM |
| `SolucaoDiscretaEikonal.md` | Dedução da solução discreta da equação Eikonal |

## [![lista4](https://img.shields.io/badge/C-A8B9CC?logo=c&logoColor=white)](lista4/) Lista 4 — Estatísticas de ordem

Compilação: `cd lista4 && make` (para outra otimização, use `OPT=-O0 make`).

- **Seleção:** `randomized_select` × `median_select` (mediana das medianas), cronometrados com entradas aleatórias e ordenadas.
- **Mínimo e máximo:** cálculo simultâneo (cerca de 3n/2 comparações) × cálculo separado (2n − 2 comparações).
- **Problema da agência postal:** ponto ótimo com distância de Manhattan, encontrado pela mediana ponderada em cada eixo.

| Programa | Descrição |
|----------|-----------|
| `selection_main` | Benchmark dos dois algoritmos de seleção (`selection.c`) |
| `selection_test` | Teste de corretude da seleção contra a lista ordenada |
| `minmax_main` | Benchmark de mínimo e máximo (`minmax.h`; há uma versão em Python em `minmax.py`) |
| `postoffice_main` | Agência postal com mediana ponderada (`weighted_median.h`) |

## [![lista5](https://img.shields.io/badge/C-A8B9CC?logo=c&logoColor=white)](lista5/) Lista 5 — Estruturas de dados e tabelas hash

Compilação: `cd lista5 && make`. Detalhes e resultados em [`lista5/README.md`](lista5/README.md).

- **Q13.** Array ordenado, lista encadeada não ordenada e árvore rubro-negra: tempos de inserção e busca para *n* crescente.
- **Q14.** Hash com encadeamento × endereçamento aberto em busca (com e sem sucesso), inserção, remoção e ciclos de remoção e inserção (efeito das marcas `DELETED`).
- **Q15.** Sondagem linear × hashing duplo, considerando o efeito da cache e o agrupamento primário e secundário.

| Programa | Descrição |
|----------|-----------|
| `estruturas_main` | Q13: `array_ordenado.c`, `lista_encadeada.c`, `rubro_negra.c` |
| `test_hash_search` / `_insert` / `_remove` / `_remove_insert` | Q14: `hash_encadeamento.c` × `hash_aberto.c` |
| `test_hash_sondagem_tempo` / `_colisoes` | Q15: tempo com tabela grande e chaves que colidem em h1 |

## [![lista6](https://img.shields.io/badge/C-A8B9CC?logo=c&logoColor=white)](lista6/) Lista 6 — Grafos

Compilação: `cd lista6 && make`. Os enunciados estão em [`lista6/README.md`](lista6/README.md).

Biblioteca comum: `grafo.c` (lista de adjacência), `dfs.c`, `heap.c` (heap mínimo indexado), `conjuntos.c` (union-find com união por posto), `mst.c` (Kruskal e Prim) e `dijkstra.c`.

| Programa | Questão | Descrição |
|----------|---------|-----------|
| `dag_main` | Q16 | Ordenação topológica (via DFS) do grafo computacional de `f(x, y) = x·y + sin(x)` |
| `maze_main` | Q17 | Gera um labirinto como MST de uma grade e compara o tempo de Kruskal e de Prim |
| `rede_neural_main` | Q17 | MST sobre o grafo de uma rede neural totalmente conectada (grafo denso) e comparação de Kruskal com Prim |
| `ospf_main` | Q18 | Tabela de roteamento OSPF calculada com Dijkstra (custo = banda de referência / banda do enlace) |

As figuras (`dag.svg`, `labirinto_3x3.svg`, `rede_neural_indexacao.svg`, `topologia_ospf.jpg` etc.) ilustram os grafos usados.

## [![lista7](https://img.shields.io/badge/C-A8B9CC?logo=c&logoColor=white)](lista7/) Lista 7 — Paralelismo com OpenMP

Compilação: `cd lista7 && make` (requer `-fopenmp` e a biblioteca `mpascalops`). Os enunciados estão em [`lista7/README.md`](lista7/README.md).

- **Q19.** Relação entre as primitivas *spawn*, *sync* e *parallel for* e o OpenMP (`omp task`, `omp taskwait`, `omp parallel for`).
- **Q20.** Paralelização da multiplicação recursiva de matrizes da Lista 2 com tasks e corte sequencial (`CUTOFF`).
- **Q21.** Análise de *speedup* e eficiência com o PaScal Analyzer, usando 1–32 threads e matrizes de 256 a 4096, em um nó `gpu-4-h200` via SLURM.

| Programa | Descrição |
|----------|-----------|
| `fib_main` / `pfib_main` | Fibonacci sequencial e com `task`/`taskwait` (spawn/sync) |
| `pmatvec_main` | Produto matriz-vetor com `parallel for` |
| `multm_main` / `pmultm_main` | Multiplicação recursiva de matrizes, sequencial e paralela |
| `pmultm_main_job.sh` | Job SLURM que executa o `pascalanalyzer` |
| `Resultados-pmultm_main_job/` | JSON e gráficos de speedup e eficiência |

## [![lista8](https://img.shields.io/badge/C-A8B9CC?logo=c&logoColor=white)](lista8/) Lista 8 — Algoritmos online e cache

Compilação: `cd lista8 && make`. Os enunciados estão em [`lista8/README.md`](lista8/README.md).

- **Q22.** Manutenção de uma lista auto-organizável: *mover para a frente* (MTF) comparado com um algoritmo offline que conhece as frequências de acesso, com acessos uniformes ou cíclicos, para estimar estatisticamente a taxa de competitividade.
- **Q23.** Cache com política LRU comparado com o oráculo (remove o bloco cujo próximo acesso está mais longe), para verificar se a razão de *misses* depende do número de requisições *N*.
- **Q24.** Marcação aleatória × LRU sobre o traço de memória real da multiplicação recursiva de matrizes, extraído com o `lackey` do Valgrind.

| Programa | Questão | Descrição |
|----------|---------|-----------|
| `mantaining_a_list_main` | Q22 | MTF × offline em uma lista duplamente ligada (`dllist.h`); uso: `[N] [M] [--uniform \| --ciclic]` |
| `lru_main` | Q23 | LRU (`cache_lru.c`) × oráculo; uso: `N [K]` |
| `multm_main` | Q24 | Multiplicação recursiva de matrizes, com o trecho a rastrear entre `TRACE_BEGIN` e `TRACE_END` |
| `lru_random_main` | Q24 | LRU × marcação aleatória (`cache_random.c`) sobre um traço; uso: `TRACE [K] [SEED] [BLOCK_SIZE]` |

O traço é gerado com `make trace-multm N=32` (requer `valgrind`) e já está versionado em `multm_n32.data.trace`. O script `run_lru_random.sh` varia *k* e a semente e grava o resultado em `lru_random_k.csv`. As figuras `simulacao_s_l_freq.svg` e `troca_de_nos.svg` ilustram a Q22.

## [![lista9](https://img.shields.io/badge/C++-00599C?logo=cplusplus&logoColor=white)](lista9/) Lista 9 — Sistemas lineares, LU e LUP

Compilação: `cd lista9 && make`. Os enunciados estão em [`lista9/README.md`](lista9/README.md).

Os programas leem o sistema Ax = b de um arquivo `.cfg` passado como argumento (padrão: `exemplo_pivot_nao_nulo.cfg`). Formato: `n`, as *n* linhas de *A* e uma linha com *b*.

- **Q25.** Resolução de Ax = b por decomposição *LU* (A = LU), seguida de substituição direta (Ly = b) e substituição reversa (Ux = y).
- **Q26.** Decomposição *LUP* (PA = LU) com pivoteamento parcial: em cada coluna, o pivô é o de maior valor absoluto. Funciona para qualquer A não singular e detecta matriz singular. O arquivo `exemplo_pivot_nulo.cfg` traz um sistema não singular em que a LU encontra um pivô nulo e dá `nan`, mas a LUP resolve.
- **Q27.** Inversa de A resolvendo A x<sub>j</sub> = e<sub>j</sub> para cada coluna *j* da identidade, por LU e por LUP. O resultado é verificado com o produto A·A<sup>−1</sup>, que deve dar a identidade.

| Programa | Questão | Descrição |
|----------|---------|-----------|
| `LU_solver_main` | Q25 | Resolve Ax = b por LU e imprime *x* |
| `LUP_main` | Q26 | Decomposição LUP; imprime P, L, U e verifica P·A = L·U |
| `inv_main` | Q27 | Inversa por LU e por LUP, com a verificação A·A<sup>−1</sup> = I |

Biblioteca comum: `lu.cpp` (`LU_decompor`, `LU_solver`, eliminação de Gauss e as substituições), `lup.cpp` (`LUP_decompor` e `LUP_solver`, que reutilizam `lu.h`), `matriz.cpp` (classe `Matriz` e produto matricial) e `read_input.h` (leitura do `.cfg`).

## [![lista10](https://img.shields.io/badge/C++-00599C?logo=cplusplus&logoColor=white)](lista10/) Lista 10 — Programação linear e simplex

Compilação: `cd lista10 && make`. Os enunciados estão em [`lista10/README.md`](lista10/README.md).

O problema é lido de `tableau.cfg` na forma padrão max c<sup>T</sup>x s.a. Ax ≤ b, x ≥ 0 (formato: `m`, `n`, os *n* coeficientes de *c* e as *m* linhas `a_i1 … a_in b_i`).

- **Q28.** Construção do tableau inicial: linha *z* com −c<sup>T</sup>, matriz *A* com a identidade das folgas e coluna *b*; a base inicial são as folgas.
- **Q29.** Método simplex sobre o tableau (regra de Dantzig e teste da razão mínima). Identifica solução ótima, problema ilimitado, base inicial inviável (algum b<sub>i</sub> < 0) e limite de iterações (proteção contra ciclagem).
- **Q30.** Solução ótima do dual a partir do tableau ótimo do primal: os valores do dual são os coeficientes da linha *z* nas colunas das folgas s<sub>1</sub>…s<sub>m</sub>.

| Programa | Questão | Descrição |
|----------|---------|-----------|
| `tableau_main` | Q28 | Monta e imprime o tableau inicial (`tableau.cpp`) |
| `simplex_main` | Q29–Q30 | Resolve o problema e imprime o tableau ótimo, *z* e *x* (`simplex.cpp`) |

## [![lista11](https://img.shields.io/badge/C++-00599C?logo=cplusplus&logoColor=white)](lista11/) Lista 11 — DFT e FFT

Compilação: `cd lista11 && make`. Os enunciados estão em [`lista11/README.md`](lista11/README.md).

- **Q31.** DFT de um polinômio arbitrário: avaliação de A(x) nas *n* raízes *n*-ésimas complexas da unidade, com ω<sub>n</sub> = e<sup>2πi/n</sup>, em O(n²).
- **Q32.** FFT recursiva (divisão em coeficientes pares e ímpares) em O(n lg n) e comparação do tempo com a DFT para n = 64 a 8192.
- **Q33.** Demonstração de que a FFT está correta: o produto de dois polinômios calculado pela convolução dos coeficientes coincide com o calculado pela representação ponto-valor (FFT, produto ponto a ponto e FFT inversa).

| Programa | Questão | Descrição |
|----------|---------|-----------|
| `dft_main` | Q31 | DFT do polinômio de `dft.cfg` (`dft.cpp`) |
| `fft_main` | Q32 | FFT do mesmo polinômio, com a mesma saída da DFT (`fft.cpp`) |
| `fft_dft_compare_main` | Q32 | Tempo da DFT × FFT para *n* crescente |
| `conv_main` | Q33 | Produto dos polinômios de `conv.cfg` por convolução e por FFT (`conv.cpp`) |

---

## Como executar

**Python (listas 1–3)**, com [uv](https://docs.astral.sh/uv/) e Python ≥ 3.12:

```bash
uv sync
uv run jupyter lab        # abre os notebooks Lista*-Experimentos.ipynb
make multm                # executa lista2/multm.py
make trabalhadores        # executa lista2/trabalhadores.py
make fmm                  # executa lista3/fmm.py
```

**C e C++ (listas 4–11):**

```bash
cd listaN && make         # compila todos os programas da lista
./<programa>              # nas listas 8 a 11: ./<programa>.out
make clean
```
