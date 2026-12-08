// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1172
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50597333
// Tentativa: 2
// Codigo Produzido dia: 07/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>
#include <stdlib.h>

int main() {
    int *vet = (int *) malloc(sizeof(int) * 10);
    
    for (int i = 0; i < 10; i++) {
        scanf("%d", (vet + i));
        if (*(vet + i) <= 0) *(vet + i) = 1;
    }

    for (int i = 0; i < 10; i++) {
        printf("X[%d] = %d\n", i, *(vet + i));
    }

    free(vet);
    return 0;
}
