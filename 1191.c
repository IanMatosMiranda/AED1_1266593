// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1191
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50589455
// Tentativa: 2
// Codigo Produzido dia: 05/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>
#include <string.h>

// Esse exercicio foi em grande parte uma copia do 1194, então o imprimir o Posfixo veio de lá e foi modificado levemente para a formatação do exercicio.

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
    char vPrefixo[30];
    char vInfixo[30];

    while (scanf("%s %s", vPrefixo, vInfixo) == 2) {
        int size = strlen(vPrefixo);
        // Caso não pudesse utilizar string.h posso só fazer um for que vai até o '\0' e conta quantos foi até ali
        int preIdx = 0;

        imprimirPosfixo(vPrefixo, vInfixo, 0, size - 1, &preIdx);
        printf("\n");
    }

    return 0;
}
