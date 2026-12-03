// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1062
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50578944
// Tentativa: 3
// Codigo Produzido dia: 03/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>

int main() {
    int N;
    int desejado[1005];
    int pilha[1005];

    while (scanf("%d", &N) == 1 && N != 0) {
        while (1) {
            scanf("%d", &desejado[0]);

            if (desejado[0] == 0) {
                break;
            }

            for (int i = 1; i < N; i++) {
                scanf("%d", &desejado[i]);
            }

            int topo = 0;
            int j = 0;

            for (int v = 1; v <= N; v++) {
                pilha[topo++] = v;

                while (topo > 0 && pilha[topo - 1] == desejado[j]) {
                    topo--;
                    j++;
                }
            }

            if (topo == 0) {
                printf("Yes\n");
            } else {
                printf("No\n");
            }
        }
        printf("\n");
    }

    return 0;
}
