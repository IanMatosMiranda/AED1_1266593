// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1194
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50585801
// Tentativa: 2
// Codigo Produzido dia: 05/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>

void imprimirPosfixo(char vP[], char vI[], int inicio, int fim, int *preIdx) {
    if (inicio > fim) {
        return;
    }

    char raiz = vP[*preIdx];
    (*preIdx)++;

    int pos = inicio;
    while (vI[pos] != raiz) {
        pos++;
    }

    imprimirPosfixo(vP, vI, inicio, pos - 1, preIdx);
    imprimirPosfixo(vP, vI, pos + 1, fim, preIdx);
    printf("%c", raiz);
}

int main() {
    char vPrefixo[53];
    char vInfixo[53];
    int c, size;

    scanf("%d", &c);
    for (int i = 0; i < c; i++) {
        scanf("%d %s %s", &size, vPrefixo, vInfixo);
        
        int preIdx = 0;
        imprimirPosfixo(vPrefixo, vInfixo, 0, size - 1, &preIdx);
        printf("\n");
    }

    return 0;
}
