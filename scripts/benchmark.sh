#!/bin/bash
# ===== PESSOA 3: script de benchmark =====
# Uso (a partir da raiz do repo): bash scripts/benchmark.sh [N] [repeticoes]
#
# Para cada modo (0=for-static, 1=for-dynamic, 2=tasks) e cada numero de
# threads, roda o programa REP vezes, tira a media aritmetica dos tempos e
# calcula:
#     speedup    = T_seq / T_par
#     eficiencia = speedup / threads
# Tambem confere se a contagem de primos e igual a da versao sequencial.
#
# Variaveis opcionais (ex.: THREADS="1 2 4 8 16" bash scripts/benchmark.sh):
#     THREADS="1 2 4 8"   numeros de threads testados
#     MODOS="0 1 2"       modos testados
#     CC=gcc              compilador
#     CSV=arquivo.csv     salva tambem os resultados (com cada tempo) em CSV

export LC_ALL=C                       # ponto decimal no awk/printf
N=${1:-20000000}; REP=${2:-3}
THREADS=${THREADS:-"1 2 4 8"}
MODOS=${MODOS:-"0 1 2"}
CC=${CC:-gcc}
case $CSV in ""|/*) ;; *) CSV="$PWD/$CSV" ;; esac   # caminho relativo ao local de chamada

cd "$(dirname "$0")/.." || exit 1     # sempre a partir da raiz do repo
BIN=$(mktemp -d) || exit 1
trap 'rm -rf "$BIN"' EXIT

# ---------- compilacao ----------
# gcc aceita -fopenmp direto. No macOS, "gcc" e o clang da Apple, que so
# compila OpenMP com -Xpreprocessor -fopenmp e a libomp (brew install libomp).
OMPFLAGS="-fopenmp"
if ! echo 'int main(void){return 0;}' | $CC -fopenmp -x c - -o "$BIN/teste" 2>/dev/null; then
    LIBOMP=$(brew --prefix libomp 2>/dev/null)
    if [ -n "$LIBOMP" ] && [ -d "$LIBOMP/include" ]; then
        OMPFLAGS="-Xpreprocessor -fopenmp -I$LIBOMP/include -L$LIBOMP/lib -lomp"
    else
        echo "ERRO: '$CC' nao suporta -fopenmp (no macOS: brew install libomp)" >&2
        exit 1
    fi
fi
$CC -O2 -o "$BIN/primos_seq" seq/primos_seq.c -lm || exit 1
$CC -O2 $OMPFLAGS -o "$BIN/primos_omp" omp/primos_omp.c -lm || exit 1

# ---------- medicao ----------
# medir CMD...: roda CMD REP vezes e preenche
#   M_PRIMOS (contagem; "DIVERGENTE" se mudar entre execucoes),
#   M_MEDIA  (media dos tempos), M_MEDIANA e M_TEMPOS (separados por ';').
medir() {
    local r out p t lista=""
    M_PRIMOS=""
    for ((r = 1; r <= REP; r++)); do
        out=$("$@") || { echo "ERRO ao executar: $*" >&2; exit 1; }
        p=$(echo "$out" | sed -n 's/.*primos=\([0-9]*\).*/\1/p')
        t=$(echo "$out" | sed -n 's/.*tempo=\([0-9.]*\).*/\1/p')
        if [ -z "$p" ] || [ -z "$t" ]; then
            echo "ERRO: saida inesperada: $out" >&2; exit 1
        fi
        if [ -z "$M_PRIMOS" ]; then M_PRIMOS=$p
        elif [ "$p" != "$M_PRIMOS" ]; then M_PRIMOS="DIVERGENTE"; fi
        lista="$lista $t"
    done
    # 6 casas na media: com N pequeno cada tempo tem so 0,1 ms de resolucao
    # (4 casas na saida dos programas) e a media de varias execucoes
    # recupera parte dessa precisao.
    M_MEDIA=$(echo $lista | awk '{s = 0; for (i = 1; i <= NF; i++) s += $i; printf "%.6f", s / NF}')
    # mediana: menos sensivel a picos isolados (outro processo usando a CPU)
    M_MEDIANA=$(echo $lista | tr ' ' '\n' | sort -n | awk '{v[NR] = $1}
        END { if (NR % 2) m = v[(NR + 1) / 2]; else m = (v[NR / 2] + v[NR / 2 + 1]) / 2; printf "%.6f", m }')
    M_TEMPOS=$(echo $lista | tr ' ' ';')
}

# divide a / b com 2 casas; "-" se b for zero (tempo abaixo da resolucao)
div() { awk -v a="$1" -v b="$2" 'BEGIN { if (b > 0) printf "%.2f", a / b; else printf "-" }'; }

nome_modo() {
    case $1 in 0) echo "for-static" ;; 1) echo "for-dynamic" ;; 2) echo "tasks" ;; *) echo "modo$1" ;; esac
}

echo "== Benchmark: N=$N, $REP repeticoes por configuracao (tempo = media) =="
echo "Compilacao: $CC -O2 $OMPFLAGS"
echo

# Aquecimento (descartado): as primeiras execucoes costumam ser mais lentas
# (frequencia da CPU subindo), o que distorceria a media. Usa um N fixo de
# 5 milhoes para o aquecimento durar o bastante mesmo quando o N testado e pequeno.
"$BIN/primos_seq" 5000000 > /dev/null
"$BIN/primos_omp" 5000000 8 1 > /dev/null

medir "$BIN/primos_seq" "$N"
T_SEQ=$M_MEDIA; P_SEQ=$M_PRIMOS
printf "%-12s %7s %10s   mediana: %s s\n" "sequencial" "primos=$P_SEQ" "$T_SEQ s" "$M_MEDIANA"
echo "             tempos individuais: $M_TEMPOS"
echo

[ -n "$CSV" ] && echo "modo,threads,tempo_medio_s,mediana_s,speedup,eficiencia,primos,igual_seq,tempos_s" > "$CSV"
[ -n "$CSV" ] && echo "sequencial,1,$T_SEQ,$M_MEDIANA,1.00,1.00,$P_SEQ,sim,$M_TEMPOS" >> "$CSV"

echo "speedup = T_seq / T_par e eficiencia = speedup / threads (com as medias)"
printf "%-12s %7s %10s %10s %8s %10s %9s %6s\n" "modo" "threads" "media(s)" "mediana(s)" "speedup" "eficiencia" "primos" "igual?"
printf "%-12s %7s %10s %10s %8s %10s %9s %6s\n" "------------" "-------" "----------" "----------" "--------" "----------" "---------" "------"
ERROS=0
for modo in $MODOS; do
    for t in $THREADS; do
        medir "$BIN/primos_omp" "$N" "$t" "$modo"
        sp=$(div "$T_SEQ" "$M_MEDIA")
        ef=$( [ "$sp" = "-" ] && echo "-" || div "$sp" "$t")
        if [ "$M_PRIMOS" = "$P_SEQ" ]; then ok="sim"; else ok="NAO"; ERROS=$((ERROS + 1)); fi
        printf "%-12s %7s %10s %10s %8s %10s %9s %6s\n" "$(nome_modo "$modo")" "$t" "$M_MEDIA" "$M_MEDIANA" "$sp" "$ef" "$M_PRIMOS" "$ok"
        [ -n "$CSV" ] && echo "$(nome_modo "$modo"),$t,$M_MEDIA,$M_MEDIANA,$sp,$ef,$M_PRIMOS,$ok,$M_TEMPOS" >> "$CSV"
    done
done

echo
if [ "$ERROS" -eq 0 ]; then
    echo "Todas as contagens iguais a versao sequencial ($P_SEQ primos)."
else
    echo "ATENCAO: $ERROS configuracao(oes) com contagem diferente da sequencial!"
    exit 1
fi
[ -n "$CSV" ] && echo "Resultados salvos em $CSV"
exit 0
