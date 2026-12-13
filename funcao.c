#include "utils.h"
#include "funcao.h"

int modo = 0;
int num_aval = 0;
int num_invalidas = 0;

// numero de pares incompativeis com os dois projetos escolhidos
int conta_conflitos(int sol[])
{
    int k, total = 0;

    for (k = 0; k < M; k++)
        if (sol[a[k]] == 1 && sol[b[k]] == 1)
            total++;
    return total;
}

// soma dos beneficios dos projetos escolhidos
int calcula_beneficio(int sol[])
{
    int i, soma = 0;

    for (i = 0; i < N; i++)
        if (sol[i] == 1)
            soma += v[i];
    return soma;
}

// maior beneficio de todos os projetos
int maior_beneficio(void)
{
    int i, maior = v[0];

    for (i = 1; i < N; i++)
        if (v[i] > maior)
            maior = v[i];
    return maior;
}

// penalizacao: cada conflito tira PEN ao beneficio
int penaliza(int sol[])
{
    int pen = maior_beneficio() + 1;

    return calcula_beneficio(sol) - pen * conta_conflitos(sol);
}

// reparacao: em cada par em conflito tira o projeto com menor beneficio
void repara(int sol[])
{
    int k;

    // tirar um projeto nunca cria conflitos novos, por isso basta uma passagem
    for (k = 0; k < M; k++) {
        if (sol[a[k]] == 1 && sol[b[k]] == 1) {
            if (v[a[k]] < v[b[k]])
                sol[a[k]] = 0;
            else if (v[b[k]] < v[a[k]])
                sol[b[k]] = 0;
            else if (random_l_h(0, 1) == 0)   // empate: ao acaso
                sol[a[k]] = 0;
            else
                sol[b[k]] = 0;
        }
    }
}

// avalia a solucao conforme o modo (na reparacao a sol fica alterada)
int avalia(int sol[])
{
    num_aval++;
    if (conta_conflitos(sol) > 0)
        num_invalidas++;

    if (modo == 0)
        return penaliza(sol);

    repara(sol);
    return calcula_beneficio(sol);
}
