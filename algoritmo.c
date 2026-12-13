#include <math.h>
#include "utils.h"
#include "funcao.h"
#include "algoritmo.h"

// copia a solucao orig para dest
void copia(int dest[], int orig[])
{
    int i;

    for (i = 0; i < N; i++)
        dest[i] = orig[i];
}

// vizinhanca 1: troca um bit ao acaso
void vizinho1(int sol[], int nova[])
{
    int p;

    copia(nova, sol);
    p = random_l_h(0, N - 1);
    nova[p] = 1 - nova[p];
}

// vizinhanca 2: junta um projeto nao escolhido e tira os incompativeis com ele
void vizinho2(int sol[], int nova[])
{
    int fora[MAX_N];   // projetos nao escolhidos
    int i, k, n_fora = 0, p;

    for (i = 0; i < N; i++)
        if (sol[i] == 0)
            fora[n_fora++] = i;

    // estao todos escolhidos: nao ha nada para juntar, troca um bit
    if (n_fora == 0) {
        vizinho1(sol, nova);
        return;
    }

    copia(nova, sol);
    p = fora[random_l_h(0, n_fora - 1)];
    nova[p] = 1;
    for (k = 0; k < M; k++) {
        if (a[k] == p)
            nova[b[k]] = 0;
        else if (b[k] == p)
            nova[a[k]] = 0;
    }
}

// trepa-colinas first-choice; no fim sol fica com a melhor solucao
int trepa_colinas(int sol[], int num_iter, int viz, int iguais)
{
    int nova[MAX_N], melhor[MAX_N];
    int custo, custo_viz, custo_melhor, i;

    custo = avalia(sol);
    copia(melhor, sol);
    custo_melhor = custo;

    for (i = 0; i < num_iter; i++) {
        if (viz == 1)
            vizinho1(sol, nova);
        else
            vizinho2(sol, nova);
        custo_viz = avalia(nova);

        // aceita se for melhor (ou igual, se iguais == 1)
        if (custo_viz > custo || (iguais == 1 && custo_viz == custo)) {
            copia(sol, nova);
            custo = custo_viz;
        }

        // guarda a melhor solucao encontrada
        if (custo > custo_melhor) {
            copia(melhor, sol);
            custo_melhor = custo;
        }
    }

    copia(sol, melhor);
    return custo_melhor;
}

// recristalizacao simulada; no fim sol fica com a melhor solucao
int recristalizacao(int sol[], double t_ini, double t_fim, double fator, int viz)
{
    int nova[MAX_N], melhor[MAX_N];
    int custo, custo_viz, custo_melhor;
    double t = t_ini;

    custo = avalia(sol);
    copia(melhor, sol);
    custo_melhor = custo;

    while (t > t_fim) {
        if (viz == 1)
            vizinho1(sol, nova);
        else
            vizinho2(sol, nova);
        custo_viz = avalia(nova);

        // aceita se nao for pior; se for pior, com probabilidade exp(delta / t)
        if (custo_viz >= custo || rand_01() < exp((custo_viz - custo) / t)) {
            copia(sol, nova);
            custo = custo_viz;
        }

        // guarda a melhor solucao encontrada
        if (custo > custo_melhor) {
            copia(melhor, sol);
            custo_melhor = custo;
        }

        t = t * fator;   // arrefecimento
    }

    copia(sol, melhor);
    return custo_melhor;
}

// ---------------- algoritmo genetico ----------------

int pop[MAX_POP][MAX_N];    // populacao
int fit[MAX_POP];           // fitness de cada individuo
int pais[MAX_POP][MAX_N];   // pais escolhidos (depois viram filhos)

// avalia todos os individuos (na reparacao ficam reparados)
void avalia_pop(int tam)
{
    int i;

    for (i = 0; i < tam; i++)
        fit[i] = avalia(pop[i]);
}

// indice do melhor individuo
int indice_melhor(int tam)
{
    int i, m = 0;

    for (i = 1; i < tam; i++)
        if (fit[i] > fit[m])
            m = i;
    return m;
}

// indice do pior individuo
int indice_pior(int tam)
{
    int i, p = 0;

    for (i = 1; i < tam; i++)
        if (fit[i] < fit[p])
            p = i;
    return p;
}

// torneio binario: escolhe dois ao acaso e fica o melhor
int torneio(int tam)
{
    int x, y;

    x = random_l_h(0, tam - 1);
    do {
        y = random_l_h(0, tam - 1);
    } while (y == x);

    if (fit[x] > fit[y])
        return x;
    return y;
}

// roleta: peso = fitness - minimo + 1 (sempre positivo)
int roleta(int tam)
{
    int i, minimo = fit[indice_pior(tam)];
    double soma = 0, r;

    for (i = 0; i < tam; i++)
        soma += fit[i] - minimo + 1;

    r = rand_01() * soma;
    for (i = 0; i < tam; i++) {
        r -= fit[i] - minimo + 1;
        if (r < 0)
            return i;
    }
    return tam - 1;   // so acontece se rand_01() der exatamente 1
}

// recombinacao com um ponto de corte entre dois pais
void um_ponto(int p1[], int p2[])
{
    int i, corte, aux;

    if (N < 2)
        return;
    corte = random_l_h(1, N - 1);
    for (i = corte; i < N; i++) {
        aux = p1[i];
        p1[i] = p2[i];
        p2[i] = aux;
    }
}

// recombinacao uniforme: cada gene troca com probabilidade 0.5
void uniforme(int p1[], int p2[])
{
    int i, aux;

    for (i = 0; i < N; i++) {
        if (rand_01() < 0.5) {
            aux = p1[i];
            p1[i] = p2[i];
            p2[i] = aux;
        }
    }
}

// mutacao por troca de bit: cada gene troca com probabilidade pm
void muta_bit(int ind[], double pm)
{
    int i;

    for (i = 0; i < N; i++)
        if (rand_01() < pm)
            ind[i] = 1 - ind[i];
}

// mutacao por troca de dois genes: com probabilidade pm troca um 1 com um 0
void muta_troca(int ind[], double pm)
{
    int p1, p0, tentativas = 0;

    if (rand_01() >= pm)
        return;

    // procura uma posicao com 1 e outra com 0 (desiste se nao encontrar)
    do {
        p1 = random_l_h(0, N - 1);
        p0 = random_l_h(0, N - 1);
        tentativas++;
    } while ((ind[p1] != 1 || ind[p0] != 0) && tentativas < 100);

    if (ind[p1] == 1 && ind[p0] == 0) {
        ind[p1] = 0;
        ind[p0] = 1;
    }
}

// algoritmo genetico; no fim sol fica com a melhor solucao
// sel: 1 = torneio, 2 = roleta; rec: 1 = um ponto, 2 = uniforme;
// mut: 1 = troca de bit, 2 = troca de dois genes
// iter_tc > 0 (hibrido 1): cada individuo inicial e melhorado pelo trepa-colinas
int genetico(int sol[], int tam, int num_ger, double pr, double pm,
             int sel, int rec, int mut, int iter_tc, int viz, int iguais)
{
    int elite[MAX_N];
    int i, g, k, fit_elite;

    // populacao inicial aleatoria
    for (i = 0; i < tam; i++) {
        gera_sol_inicial(pop[i]);
        if (iter_tc > 0)
            fit[i] = trepa_colinas(pop[i], iter_tc, viz, iguais);
        else
            fit[i] = avalia(pop[i]);
    }

    for (g = 0; g < num_ger; g++) {
        // guarda o melhor desta geracao (elitismo de 1)
        k = indice_melhor(tam);
        copia(elite, pop[k]);
        fit_elite = fit[k];

        // selecao dos pais
        for (i = 0; i < tam; i++) {
            if (sel == 1)
                k = torneio(tam);
            else
                k = roleta(tam);
            copia(pais[i], pop[k]);
        }

        // recombinacao aos pares (se tam for impar o ultimo passa sem par)
        for (i = 0; i + 1 < tam; i += 2) {
            if (rand_01() < pr) {
                if (rec == 1)
                    um_ponto(pais[i], pais[i + 1]);
                else
                    uniforme(pais[i], pais[i + 1]);
            }
        }

        // mutacao
        for (i = 0; i < tam; i++) {
            if (mut == 1)
                muta_bit(pais[i], pm);
            else
                muta_troca(pais[i], pm);
        }

        // os filhos passam a ser a nova populacao
        for (i = 0; i < tam; i++)
            copia(pop[i], pais[i]);
        avalia_pop(tam);

        // o melhor da geracao anterior substitui o pior da nova
        k = indice_pior(tam);
        copia(pop[k], elite);
        fit[k] = fit_elite;
    }

    k = indice_melhor(tam);
    copia(sol, pop[k]);
    return fit[k];
}
