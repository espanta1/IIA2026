#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include "funcao.h"
#include "algoritmo.h"

int main(int argc, char *argv[])
{
    int sol[MAX_N];
    char *nome = "teste.txt";
    char *alg = "tc";
    int semente = 0, i;
    int viz = 1, num_iter = 1000, iguais = 0, custo;
    double t_ini = 100, t_fim = 0.01, fator = 0.99;
    int tam = 100, num_ger = 100, sel = 1, rec = 1, mut = 1;
    double pr = 0.7, pm = 0.01;

    // uso: ./projetos ficheiro modo semente tc vizinhanca iteracoes iguais
    //      ./projetos ficheiro modo semente rs vizinhanca t_inicial t_final fator
    //      ./projetos ficheiro modo semente ag tamanho geracoes pr pm selecao recombinacao mutacao
    //      ./projetos ficheiro modo semente h1 tamanho geracoes pr pm selecao recombinacao mutacao vizinhanca iteracoes iguais
    //      ./projetos ficheiro modo semente h2 tamanho geracoes pr pm selecao recombinacao mutacao vizinhanca t_inicial t_final fator
    // semente 0 = usar a hora atual
    if (argc > 1) nome = argv[1];
    if (argc > 2) modo = atoi(argv[2]);      // 0 = penalizacao, 1 = reparacao
    if (argc > 3) semente = atoi(argv[3]);
    if (argc > 4) alg = argv[4];             // tc, rs, ag, h1 ou h2

    if (strcmp(alg, "tc") == 0) {
        if (argc > 5) viz = atoi(argv[5]);        // 1 ou 2
        if (argc > 6) num_iter = atoi(argv[6]);
        if (argc > 7) iguais = atoi(argv[7]);     // 0 ou 1
    } else if (strcmp(alg, "rs") == 0) {
        if (argc > 5) viz = atoi(argv[5]);
        if (argc > 6) t_ini = atof(argv[6]);
        if (argc > 7) t_fim = atof(argv[7]);
        if (argc > 8) fator = atof(argv[8]);
        // com fator >= 1 ou t_final <= 0 o ciclo nunca acabava
        if (t_fim <= 0 || t_ini <= t_fim || fator <= 0 || fator >= 1) {
            printf("Erro: tem de ser 0 < t_final < t_inicial e 0 < fator < 1\n");
            return 1;
        }
    } else if (strcmp(alg, "ag") == 0 || strcmp(alg, "h1") == 0 || strcmp(alg, "h2") == 0) {
        if (argc > 5) tam = atoi(argv[5]);
        if (argc > 6) num_ger = atoi(argv[6]);
        if (argc > 7) pr = atof(argv[7]);
        if (argc > 8) pm = atof(argv[8]);
        if (argc > 9) sel = atoi(argv[9]);    // 1 = torneio, 2 = roleta
        if (argc > 10) rec = atoi(argv[10]);  // 1 = um ponto, 2 = uniforme
        if (argc > 11) mut = atoi(argv[11]);  // 1 = troca de bit, 2 = troca de dois genes
        if (argc > 12) viz = atoi(argv[12]);  // vizinhanca da pesquisa local dos hibridos
        if (strcmp(alg, "h1") == 0) {         // h1: trepa-colinas
            if (argc > 13) num_iter = atoi(argv[13]);
            if (argc > 14) iguais = atoi(argv[14]);
        }
        if (strcmp(alg, "h2") == 0) {         // h2: recristalizacao simulada
            if (argc > 13) t_ini = atof(argv[13]);
            if (argc > 14) t_fim = atof(argv[14]);
            if (argc > 15) fator = atof(argv[15]);
            if (t_fim <= 0 || t_ini <= t_fim || fator <= 0 || fator >= 1) {
                printf("Erro: tem de ser 0 < t_final < t_inicial e 0 < fator < 1\n");
                return 1;
            }
        }
        if (tam < 2 || tam > MAX_POP || num_ger < 0 || pr < 0 || pr > 1 || pm < 0 || pm > 1
            || sel < 1 || sel > 2 || rec < 1 || rec > 2 || mut < 1 || mut > 2) {
            printf("Erro: parametros do algoritmo genetico invalidos\n");
            return 1;
        }
    } else {
        printf("Erro: algoritmo tem de ser tc, rs, ag, h1 ou h2\n");
        return 1;
    }

    if (modo < 0 || modo > 1) {
        printf("Erro: modo tem de ser 0 ou 1\n");
        return 1;
    }

    if (viz < 1 || viz > 2) {
        printf("Erro: vizinhanca tem de ser 1 ou 2\n");
        return 1;
    }

    if (!ler_dados(nome))
        return 1;

    if (semente > 0)
        srand(semente);   // semente fixa: a execucao pode ser repetida
    else
        init_rand();

    if (strcmp(alg, "ag") == 0) {
        custo = genetico(sol, tam, num_ger, pr, pm, sel, rec, mut, 0, viz, iguais);
        printf("Genetico (modo %d, pop %d, %d geracoes, pr %g, pm %g, sel %d, rec %d, mut %d):\n",
               modo, tam, num_ger, pr, pm, sel, rec, mut);
    } else if (strcmp(alg, "h1") == 0) {
        // hibrido 1: trepa-colinas em cada individuo inicial e depois genetico
        custo = genetico(sol, tam, num_ger, pr, pm, sel, rec, mut, num_iter, viz, iguais);
        printf("Hibrido 1 (trepa-colinas na populacao inicial, %d iter, viz %d, + genetico):\n", num_iter, viz);
    } else if (strcmp(alg, "h2") == 0) {
        // hibrido 2: genetico e depois recristalizacao simulada na melhor solucao
        genetico(sol, tam, num_ger, pr, pm, sel, rec, mut, 0, viz, iguais);
        custo = recristalizacao(sol, t_ini, t_fim, fator, viz);
        printf("Hibrido 2 (genetico + recristalizacao no fim, viz %d, T %g -> %g, fator %g):\n",
               viz, t_ini, t_fim, fator);
    } else {
        gera_sol_inicial(sol);
        printf("Inicial:\n");
        escreve_sol(sol);
        if (strcmp(alg, "tc") == 0) {
            custo = trepa_colinas(sol, num_iter, viz, iguais);
            printf("Trepa-colinas (modo %d, viz %d, %d iter, iguais %d):\n",
                   modo, viz, num_iter, iguais);
        } else {
            custo = recristalizacao(sol, t_ini, t_fim, fator, viz);
            printf("Recristalizacao (modo %d, viz %d, T %g -> %g, fator %g):\n",
                   modo, viz, t_ini, t_fim, fator);
        }
    }

    escreve_sol(sol);
    printf("Fitness: %d  Beneficio: %d  Conflitos: %d\n",
           custo, calcula_beneficio(sol), conta_conflitos(sol));
    printf("Invalidas: %d de %d (%.1f%%)\n", num_invalidas, num_aval,
           100.0 * num_invalidas / num_aval);

    // linha para o script de testes: beneficio;conflitos;fitness;avaliacoes;invalidas;solucao
    printf("CSV;%d;%d;%d;%d;%d;", calcula_beneficio(sol), conta_conflitos(sol),
           custo, num_aval, num_invalidas);
    for (i = 0; i < N; i++)
        printf("%d", sol[i]);
    printf("\n");
    return 0;
}
