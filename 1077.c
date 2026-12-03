// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1077
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50094283
// Tentativa: 3
// Codigo Produzido dia: 24/09/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>

int precedencia(char operador) {
    if (operador == '^') return 3;
    if (operador == '*' || operador == '/') return 2;
    if (operador == '+' || operador == '-') return 1;
    return 0;
}

void processarExpressao(char infixa[], char posfixa[]) {
    char stack[400];
    int indexStack = 0;
    int posFixaIndex = 0;

    for (int i = 0; infixa[i] != '\0'; i++) {
        char c = infixa[i];

        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            posfixa[posFixaIndex++] = c;
        } else if (c == '(') {
            stack[indexStack++] = c;
        } else if (c == ')') {
            while (indexStack > 0 && stack[indexStack - 1] != '(') {
                posfixa[posFixaIndex++] = stack[--indexStack];
            }
            if (indexStack > 0) indexStack--;
        } else {
            while (indexStack > 0 && precedencia(stack[indexStack - 1]) >= precedencia(c)) {
                if (c == '^' && stack[indexStack - 1] == '^') break;
                posfixa[posFixaIndex++] = stack[--indexStack];
            }
            stack[indexStack++] = c;
        }
    }

    while (indexStack > 0) {
        posfixa[posFixaIndex++] = stack[--indexStack];
    }
    posfixa[posFixaIndex] = '\0';
}

int main() {
    int quantidade;

    if (scanf("%d", &quantidade) != 1) return 0;
    
    for (int i = 0; i < quantidade; i++) {
        char infixa[400];
        char posfixa[400];
        
        scanf("%s", infixa);
        
        processarExpressao(infixa, posfixa);
        printf("%s\n", posfixa);
    }
    
    return 0;
}
