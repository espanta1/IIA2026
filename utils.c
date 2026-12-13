#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "utils.h"

int N, M;
int v[MAX_N];
int a[MAX_M];
int b[MAX_M];

// le o ficheiro; devolve 1 se correu bem, 0 se houve erro
int ler_dados(char *nome)
{
    FILE *f;
    int i;

    f = fopen(nome, "r");
    if (f == NULL) {
        printf("Erro ao abrir o ficheiro %s\n", nome);
        return 0;
    }

    if (fscanf(f, "%d %d", &N, &M) != 2 || N < 1 || N > MAX_N || M < 0 || M > MAX_M) {
        printf("Erro: N ou M invalidos\n");
        fclose(f);
        return 0;
    }

    for (i = 0; i < N; i++) {
        // beneficios negativos estragavam a penalizacao (PEN podia ser <= 0)
        if (fscanf(f, "%d", &v[i]) != 1 || v[i] < 0) {
            printf("Erro a ler o beneficio %d\n", i + 1);
            fclose(f);
            return 0;
        }
    }

    for (i = 0; i < M; i++) {
        if (fscanf(f, "%d %d", &a[i], &b[i]) != 2
            || a[i] < 1 || a[i] > N || b[i] < 1 || b[i] > N) {
            printf("Erro no par incompativel %d\n", i + 1);
            fclose(f);
            return 0;
        }
        // no ficheiro os indices comecam em 1, no programa em 0
        a[i]--;
        b[i]--;
    }

    fclose(f);
    return 1;
}

// inicia o gerador de numeros aleatorios
void init_rand(void)
{
    srand((unsigned) time(NULL));
}

// inteiro aleatorio entre min e max (inclusive)
int random_l_h(int min, int max)
{
    return min + rand() % (max - min + 1);
}

// real aleatorio entre 0 e 1
float rand_01(void)
{
    return (float) rand() / RAND_MAX;
}

// cada projeto fica escolhido (1) ou nao (0) ao acaso
void gera_sol_inicial(int sol[])
{
    int i;

    for (i = 0; i < N; i++)
        sol[i] = random_l_h(0, 1);
}

// mostra a solucao no ecra
void escreve_sol(int sol[])
{
    int i;

    printf("Solucao: ");
    for (i = 0; i < N; i++)
        printf("%d ", sol[i]);
    printf("\n");
}
