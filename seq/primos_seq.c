/* ===== PESSOA 1: versao SEQUENCIAL =====
 * Compilar: gcc -O2 -o primos_seq primos_seq.c -lm
 * Uso:      ./primos_seq [N]
 * Saida:    SEQ N=... primos=... tempo=... s
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* TODO (P1): implementar is_prime(long n).
 * Dicas: n < 2 -> 0; n < 4 -> 1; descarte multiplos de 2 e 3;
 * teste divisores i = 5, 11, 17... (i e i+2) enquanto i*i <= n.
 * Depois ENTREGUE esta funcao para as Pessoas 2 e 3 (copiem igual). */
static int is_prime(long n) {
    (void)n;
    return 0; /* TODO */
}

int main(int argc, char **argv) {
    long N = (argc > 1) ? atol(argv[1]) : 20000000L;
    struct timespec t0, t1;

    clock_gettime(CLOCK_MONOTONIC, &t0);
    long count = 0;
    /* TODO (P1): laco de 2 ate N contando os primos com is_prime */
    clock_gettime(CLOCK_MONOTONIC, &t1);

    double tempo = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
    printf("SEQ N=%ld primos=%ld tempo=%.4f s\n", N, count, tempo);
    return 0;
}
