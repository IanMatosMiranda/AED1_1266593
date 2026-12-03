// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 2448
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50577999
// Tentativa: 1
// Codigo Produzido dia: 03/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>
#include <stdlib.h>

int buscaBinario(int v[], int valor, int size) {
    int inicio = 0;
    int final = size - 1;
    while (inicio <= final) {
        int e = (final + inicio)/2;
        if (v[e] == valor) {
            return e;
        }
        if (v[e] > valor) {
            final = e - 1;
        } else {
            inicio = e + 1;
        }
    }
    return -1;
}

int main() {
    int N, M;
    int anterior = 0, atual;
    long long corrido = 0;
    scanf("%d %d", &N, &M);

    int casas[N];
    for (int i = 0; i < N; i++) {
        scanf("%d", &casas[i]);
    }

    int encomenda;

    for (int i = 0; i < M; i++) {
        scanf("%d", &encomenda);
        atual = buscaBinario(casas, encomenda, N);
        corrido += abs(atual - anterior);
        anterior = atual;
    }

    printf("%lld\n", corrido);

    return 0;
}
