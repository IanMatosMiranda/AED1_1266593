// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1069
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50579452
// Tentativa: 3
// Codigo Produzido dia: 08/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct pilha {
    int index;
    int valoresPilha[1005];
} pilha;

int main() {
    int n;
    scanf("%d\n", &n);

    for (int i = 0; i < n; i++) {
        char *string = (char *) malloc(1005 * sizeof(char));
        pilha *p = (pilha *) malloc(sizeof(pilha));
        p->index = 0;

        int valores = 0;
        fgets(string, 1005, stdin);

        for (int j = 0; string[j] != '\0'; j++) {
            if (string[j] == '<') {
                p->valoresPilha[p->index++] = 1;
            } else if (string[j] == '>' && p->index != 0) {
                valores++;
                p->valoresPilha[--p->index] = 0;
            }

        }
        printf("%d\n", valores); // Fiquei batendo cabeça nesse codigo por 10 minutos porque esse printf estava ainda dentro do For, dando 100% com erro.

        free(string);
        free(p);
    }

    return 0;
}
