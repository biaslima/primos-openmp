# Divisão de tarefas – Trabalho OpenMP (Primos)

**Prazo de entrega:** 02/12/2026 · **Integrantes:** P1 = [nome] · P2 = [nome] · P3 = [nome]

## Combinados
- Argumentos: `./programa N threads modo` · Saída: `MODO N=... threads=... primos=... tempo=... s`
- Compilação: `gcc -O2` (sequencial) e `gcc -O2 -fopenmp` (paralelo)
- Todos usam a mesma `is_prime` (entregue pela P1).
- Cada pessoa trabalha na própria branch e entrega por pull request.

## Responsabilidades

| | P1 – Base e sequencial | P2 – Laços paralelos | P3 – Tasks e medição |
|---|---|---|---|
| **Branch** | `p1-sequencial` | `p2-paralelo-for` | `p3-tasks-benchmark` |
| **Código** | `seq/primos_seq.c` (`is_prime` + laço); copia `is_prime` para `omp/primos_omp.c` | `modo_static` e `modo_dynamic` em `omp/primos_omp.c` | `modo_tasks` em `omp/primos_omp.c` e `scripts/benchmark.sh` |
| **Recursos OpenMP** | – | `parallel for`, `reduction`, `schedule` | `task`, `single`, `atomic` |
| **Testes** | Contagem correta (78.498 até 1 milhão) | static e dynamic iguais ao sequencial | Benchmark com 1, 2, 4, 8 threads; N grande e N pequeno |
| **Relatório** | Seções 1 e 2 | Seção 3 | Seções 4 e 5 |

## Cronograma

| Quando | Entrega | Quem |
|---|---|---|
| 30/11 manhã | `is_prime` pronta e enviada ao repositório | P1 |
| 30/11 tarde | Modos for (P2) e tasks (P3) em suas branches | P2, P3 |
| 30/11 noite | Merge das três branches na `main`; todas as versões dão a mesma contagem | Todos |
| 01/12 manhã | Benchmark rodado em máquina com vários núcleos | P3 |
| 01/12 tarde | Seções do relatório preenchidas com dados reais | Todos |
| 01/12 noite | Relatório unificado e revisado | P1 |
| 02/12 | Entrega | Todos |

## Regras do repositório
1. Ninguém faz commit direto na `main`; use pull request.
2. P2 e P3 editam funções diferentes do mesmo arquivo (`primos_omp.c`); não mexam no código da outra pessoa.
3. Commits curtos e claros, por exemplo: `P2: implementa modo_static`.
4. Antes de começar: `git pull origin main`.
5. Binários não vão para o repositório (já estão no `.gitignore`).

## Checklist final (conferir antes de entregar)
- [ ] Código sequencial em C, sem OpenMP
- [ ] Código paralelo com pelo menos dois recursos do OpenMP
- [ ] Execução com 1, 2, 4 e 8 threads
- [ ] Tempos e speedup calculados
- [ ] Resultados sequencial e paralelo equivalentes
- [ ] Relatório com problema, técnicas, testes, tabelas e análise
