#ifndef ALGORITMO_H
#define ALGORITMO_H

void copia(int dest[], int orig[]);
void vizinho1(int sol[], int nova[]);
void vizinho2(int sol[], int nova[]);
int trepa_colinas(int sol[], int num_iter, int viz, int iguais);
int recristalizacao(int sol[], double t_ini, double t_fim, double fator, int viz);

#define MAX_POP 500

int genetico(int sol[], int tam, int num_ger, double pr, double pm,
             int sel, int rec, int mut, int iter_tc, int viz, int iguais);

#endif
