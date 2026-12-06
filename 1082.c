// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1082
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50588010
// Tentativa: 2
// Codigo Produzido dia: 06/10/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>
#include <string.h>

#define MAX 26

int adj[MAX][MAX];
int visitado[MAX];
int na_ilha[MAX];
int V, E;

// Procura recusivamente todos os itens ligados a uma ilha U, marcando como ligado todos os itens
// ligados a U e fazendo o mesmo para os itens que estão ligados.
void dfs(int u) {
    visitado[u] = 1;
    na_ilha[u] = 1;

    for (int v = 0; v < V; v++) {
        if (adj[u][v] == 1 && !visitado[v]) {
            dfs(v);
        }
    }
}

int main() {
    int N;
    scanf("%d", &N);

    for (int caso = 1; caso <= N; caso++) {
        scanf("%d %d", &V, &E);

        for (int i = 0; i < MAX*MAX; i++) adj[i%MAX][i/MAX] = 0; // Limpa a matriz por causa de lixo da memoria
        for (int i = 0; i < MAX; i++) visitado[i] = 0; // Limpa o vetor por causa de lixo na memoria

        for (int i = 0; i < E; i++) {
            char c1, c2;
            scanf(" %c %c", &c1, &c2);

            int u = c1 - 'a';
            int v = c2 - 'a';

            adj[u][v] = 1;
            adj[v][u] = 1;
        }

        printf("Case #%d:\n", caso);

        int componentes = 0; // Guarda a sequencia maior presente

        for (int i = 0; i < V; i++) {
            if (!visitado[i]) {
                componentes++;

                for (int i = 0; i < MAX; i++) na_ilha[i] = 0;
    
                dfs(i);

                for (int j = 0; j < V; j++) {
                    if (na_ilha[j]) {
                        printf("%c,", j + 'a');
                    }
                }
                printf("\n");
            }
        }

        printf("%d connected components\n\n", componentes);
    }

    return 0;
}
