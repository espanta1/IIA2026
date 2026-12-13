#ifndef FUNCAO_H
#define FUNCAO_H

extern int modo;            // 0 = penalizacao, 1 = reparacao
extern int num_aval;        // avaliacoes feitas
extern int num_invalidas;   // avaliacoes de solucoes invalidas

int conta_conflitos(int sol[]);
int calcula_beneficio(int sol[]);
int avalia(int sol[]);

#endif
