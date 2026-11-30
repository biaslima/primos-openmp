/* ===== PESSOA 1: versao SEQUENCIAL =====
 * Compilar: gcc -O2 -o primos_seq primos_seq.c -lm
 * Uso:      ./primos_seq [N]
 * Saida:    SEQ N=... primos=... tempo=... s
 */
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
/* Relogio de alta resolucao no Windows */
static double agora(void) {
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
}
#else
#include <time.h>
static double agora(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}
#endif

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

int main(int argc, char **argv) {
    long N = (argc > 1) ? atol(argv[1]) : 20000000L;

    double t0 = agora();
    long count = 0;
    for (long n = 2; n <= N; n++)
        if (is_prime(n)) count++;
    double t1 = agora();

    double tempo = t1 - t0;
    printf("SEQ N=%ld primos=%ld tempo=%.4f s\n", N, count, tempo);
    return 0;
}