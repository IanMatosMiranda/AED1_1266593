// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1123
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50590266
// Tentativa: 1
// Codigo Produzido dia: 06/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>

#define INF 1000000000

int grafo[255][255];
int dist[255]; // Guarda a menor distância encontrado do grafo orgiinal até outro grafo
int visitado[255]; // Guarda os grafos percorridos

// Processamento padrão do algoritimo DIJKSTRA
int dijkstra(int n, int origem, int destino) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF; // Define a distância a todos como um numero muito maior que a soma de todos os valores juntos
        visitado[i] = 0; // Marca que nenhum foi visitado
    }

    dist[origem] = 0; // Origem até a origem é distância 0

    for (int i = 0; i < n; i++) {
        int u = -1;
        int menor = INF;

        for (int j = 0; j < n; j++) {
            if (!visitado[j] && dist[j] < menor) {
                menor = dist[j];
                u = j;
            }
        }

        if (u == -1) break; // Caso não exista uma nova menor distância ele não guarda
        visitado[u] = 1;

        // Aqui ele considera que todos os grafos são conexos (que o dist[n] para qualquer n vai ser menor que o nosso valor infinito)
        for (int v = 0; v < n; v++) {
            if (!visitado[v] && grafo[u][v] != INF) {
                if (dist[u] + grafo[u][v] < dist[v]) {
                    dist[v] = dist[u] + grafo[u][v]; // Caso o caminho novo seja menor, ele guarda como uma nova distância
                }
            }
        }
    }

    return dist[destino];
}

int main() {
    int n, m, c, k;

    while (scanf("%d %d %d %d", &n, &m, &c, &k) == 4 && (n || m || c || k)) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                grafo[i][j] = INF;
            }
        }

        for (int i = 0; i < m; i++) {
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);

            if (u >= c && v >= c) {
                grafo[u][v] = p;
                grafo[v][u] = p;
            } else if (u >= c && v < c) {
                grafo[u][v] = p;
            } else if (v >= c && u < c) {
                grafo[v][u] = p;
            } else if (u < c && v < c) {
                if (u + 1 == v) {
                    grafo[u][v] = p;
                } else if (v + 1 == u) {
                    grafo[v][u] = p;
                }
            }
        }

        printf("%d\n", dijkstra(n, k, c - 1));
    }

    return 0;
}
