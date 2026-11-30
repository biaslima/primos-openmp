#!/bin/bash
# ===== PESSOA 3: script de benchmark =====
# Uso (a partir da raiz do repo): bash scripts/benchmark.sh [N] [repeticoes]
# TODO (P3): para cada modo (0,1,2) e threads (1,2,4,8):
#   - rodar REP vezes e tirar a media dos tempos
#   - calcular speedup = T_seq / T_par e eficiencia = speedup / threads
#   - comparar a contagem de primos com a da versao sequencial
# Dica: use `sed` para extrair "tempo=..." e "primos=..." da saida,
#       e `awk` para media e divisao.
N=${1:-20000000}; REP=${2:-3}
gcc -O2 -o /tmp/primos_seq seq/primos_seq.c -lm || exit 1
gcc -O2 -fopenmp -o /tmp/primos_omp omp/primos_omp.c -lm || exit 1
echo "TODO: implementar o benchmark (N=$N, REP=$REP)"
