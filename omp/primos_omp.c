/* ===== VERSAO PARALELA (OpenMP) - trabalho em trio =====
 * Compilar: gcc -O2 -fopenmp -o primos_omp primos_omp.c -lm
 * Uso:      ./primos_omp [N] [threads] [modo]
 *   modo 0 = parallel for + reduction + schedule(static)   (PESSOA 2)
 *   modo 1 = parallel for + reduction + schedule(dynamic)  (PESSOA 2)
 *   modo 2 = tasks por blocos + atomic                      (PESSOA 3)
 * Saida: OMP[modo] N=... threads=... primos=... tempo=... s
 */
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define CHUNK 1000L

/* Testa se n e primo por divisao por tentativa.
 * - n < 2 nao e primo; 2 e 3 sao primos.
 * - multiplos de 2 e de 3 sao descartados de imediato.
 * - todo primo > 3 tem a forma 6k-1 ou 6k+1, entao basta testar os
 *   divisores i = 5, 11, 17, ... (6k-1) e i+2 = 7, 13, 19, ... (6k+1).
 * - o laco para quando i*i > n (nao ha divisor maior que raiz de n). */
static int is_prime(long n) {
    if (n < 2) return 0;
    if (n < 4) return 1;                 /* 2 e 3 */
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (long i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    return 1;
}

/* ---------- PESSOA 2 ---------- */
static long modo_static(long N) {
    long count = 0;
    /* Cada thread recebe um bloco contiguo de tamanho ~N/threads, definido
     * antes do laco. reduction cria uma copia privada de count por thread
     * e soma as copias no final, evitando condicao de corrida. */
    #pragma omp parallel for reduction(+:count) schedule(static)
    for (long n = 2; n <= N; n++)
        if (is_prime(n)) count++;
    return count;
}

static long modo_dynamic(long N) {
    long count = 0;
    /* Blocos de CHUNK iteracoes distribuidos sob demanda: a thread que
     * termina pega o proximo bloco livre. Compensa o desbalanceamento,
     * ja que numeros maiores custam mais para testar. */
    #pragma omp parallel for reduction(+:count) schedule(dynamic, CHUNK)
    for (long n = 2; n <= N; n++)
        if (is_prime(n)) count++;
    return count;
}

/* ---------- PESSOA 3 ---------- */
static long modo_tasks(long N) {
    long count = 0;
    /* TODO (P3):
     *  1) #pragma omp parallel
     *  2)   #pragma omp single   (so uma thread cria as tasks)
     *  3)   laco de blocos: ini = 2; ini <= N; ini += CHUNK
     *  4)   #pragma omp task firstprivate(ini, fim) shared(count)
     *       - conte os primos do bloco em uma variavel local
     *       - #pragma omp atomic  para somar o local em count
     */
    (void)N;
    return count;
}

int main(int argc, char **argv) {
    long N      = (argc > 1) ? atol(argv[1]) : 20000000L;
    int threads = (argc > 2) ? atoi(argv[2]) : 4;
    int modo    = (argc > 3) ? atoi(argv[3]) : 1;
    omp_set_num_threads(threads);

    double t0 = omp_get_wtime();
    long count;
    const char *nome;
    switch (modo) {
        case 0:  count = modo_static(N);  nome = "for-static";  break;
        case 2:  count = modo_tasks(N);   nome = "tasks";       break;
        default: count = modo_dynamic(N); nome = "for-dynamic"; break;
    }
    double tempo = omp_get_wtime() - t0;

    printf("OMP[%s] N=%ld threads=%d primos=%ld tempo=%.4f s\n",
           nome, N, threads, count, tempo);
    return 0;
}