# Contagem de números primos com OpenMP

Trabalho em trio – paralelização com OpenMP (entrega: 02/12/2026).

Problema: contar quantos números primos existem em [2, N], com uma versão
sequencial e uma paralela (parallel for + reduction, schedule static/dynamic, tasks + atomic).

## Estrutura
- `seq/primos_seq.c` – versão sequencial
- `omp/primos_omp.c` – versão paralela (3 modos)
- `scripts/benchmark.sh` – roda 1, 2, 4 e 8 threads e calcula speedup
- `relatorio/` – relatório técnico (PDF/Word final)
- `DIVISAO_TAREFAS.md` – quem faz o quê e prazos

## Compilar e executar
```bash
gcc -O2 -o primos_seq seq/primos_seq.c -lm
gcc -O2 -fopenmp -o primos_omp omp/primos_omp.c -lm

./primos_seq 20000000
./primos_omp 20000000 4 1     # N, threads, modo (0=static, 1=dynamic, 2=tasks)

bash scripts/benchmark.sh 20000000 3
```

## Validação
Até N = 1.000.000 devem existir **78.498** primos em todas as versões.

## Fluxo de trabalho
Veja `DIVISAO_TAREFAS.md` (branches, commits e pull requests).
