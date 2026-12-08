// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1557
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50597594
// Tentativa: 3
// Codigo Produzido dia: 08/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>
#include <stdlib.h>

int pow(int k) {
    if (k == 0) return 1;
    return 2*pow(k-1);
}

// Conta o numero de digitos no numero u;
int contarDigitos(int u) {
    int r = 0;
    while (u > 0) {
        u /= 10;
        r++;
    }
    return r;
}

int main() {
    int n;
    while (scanf("%d", &n) == 1 && n != 0) {
        int **matriz = (int **) malloc(sizeof(int *) * n);
        for (int k = 0; k < n; k++) {
            matriz[k] = (int *) malloc(sizeof(int) * n);
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                matriz[i][j] = pow(i + j);
            }
        }

        // Para ajustar a formatação do BeeCrowd
        int t = contarDigitos(matriz[n - 1][n - 1]);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j > 0) printf(" ");
                printf("%*d", t, matriz[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        // Liberando Memória
        for (int i = 0; i < n; i++) {
            free(matriz[i]);
        }
        free(matriz);
        
    }
}
