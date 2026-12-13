#ifndef UTILS_H
#define UTILS_H

#define MAX_N 500
#define MAX_M 2000

// dados do problema (globais)
extern int N, M;
extern int v[MAX_N];   // beneficio de cada projeto
extern int a[MAX_M];   // par incompativel: projeto a[k]...
extern int b[MAX_M];   // ...com projeto b[k]

int ler_dados(char *nome);
void init_rand(void);
int random_l_h(int min, int max);
float rand_01(void);
void gera_sol_inicial(int sol[]);
void escreve_sol(int sol[]);

#endif
