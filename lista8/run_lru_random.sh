#!/bin/bash
# Experimento: varia K com traco fixo e B = 64 bytes
# Uso: ./run_lru_random.sh [TRACE] [N_SEEDS]
TRACE=${1:-multm_n32.data.trace}
SEEDS=${2:-30}
B=64
KS="2 3 4 5 8 16 32 64 128 256 384"

echo "K,seed,misses_lru,misses_random,razao"
for k in $KS; do
    for s in $(seq 1 $SEEDS); do
        ./lru_random_main.out "$TRACE" "$k" "$s" "$B" | awk -v k="$k" -v s="$s" -F'= ' '
            /cache_misses_lru/    {lru=$2}
            /cache_misses_random/ {rnd=$2}
            /razao/               {r=$2}
            END {printf "%d,%d,%d,%d,%s\n", k, s, lru, rnd, r}'
    done
done
