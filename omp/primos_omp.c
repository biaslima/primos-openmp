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

/* COLAR AQUI a is_prime entregue pela Pessoa 1 (identica a da versao seq). */
static int is_prime(long n) {
    (void)n;
    return 0; /* TODO: substituir pela funcao da P1 */
}

/* ---------- PESSOA 2 ---------- */
static long modo_static(long N) {
    long count = 0;
    /* TODO (P2): #pragma omp parallel for reduction(+:count) schedule(static)
     * seguido do laco de 2 ate N. */
    (void)N;
    return count;
}

static long modo_dynamic(long N) {
    long count = 0;
    /* TODO (P2): mesmo laco, com schedule(dynamic, CHUNK). */
    (void)N;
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
