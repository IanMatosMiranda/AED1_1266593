// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1200
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50586021
// Tentativa: 4
// Codigo Produzido dia: 05/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

// Vou comentar o cidog pois esse é outro que ficou um pouco mais enorme

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char valor;
    struct No *esq;
    struct No *dir;
} No;

// Re-escrito do 1195
No* criarNo(char valor) {
    No *novo = malloc(sizeof(No));
    novo->esq = NULL;
    novo->dir = NULL;
    novo->valor = valor;
    return novo;
}

// Re-escrito do 1195
No* inserir(No *raiz, char valor) {
    if (raiz == NULL) {
        return criarNo(valor);
    }
    
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else {
        raiz->dir = inserir(raiz->dir, valor);
    }

    return raiz;
}

// Re-escrito do 1195 porém esse primeiro dentro de todas as funções é principalmente para arrumar o presentation error do beecrowd que ficava reclamando da formatação
void prefixo(No *raiz, int *primeiro) {
    if (raiz == NULL) return;
    if (*primeiro) {
        printf("%c", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %c", raiz->valor);
    }
    prefixo(raiz->esq, primeiro);
    prefixo(raiz->dir, primeiro);
}

// Mesma coisa aqui do primeiro
void infixo(No *raiz, int *primeiro) {
    if (raiz == NULL) return;
    infixo(raiz->esq, primeiro);
    if (*primeiro) {
        printf("%c", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %c", raiz->valor);
    }
    infixo(raiz->dir, primeiro);
}

// Mesma coisa aqui do primeiro
void posfixo(No *raiz, int *primeiro) {
    if (raiz == NULL) return;
    posfixo(raiz->esq, primeiro);
    posfixo(raiz->dir, primeiro);
    if (*primeiro) {
        printf("%c", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %c", raiz->valor);
    }
}

// Faz a busca como ele faz a inserção, nada de novo aqui
int search(No *raiz, char c) {
    if (raiz == NULL) return 0;
    if (raiz->valor == c) return 1;
    if (c < raiz->valor) return search(raiz->esq, c);
    return search(raiz->dir, c);
}

int main() {
    No *raiz = NULL;
    char cmd[10];
    char letra;

    // Utilizei o string.h por preguiça de ficar separando string, mas uma solução seria ver se o cmd[1] == ' '
    // porque ai temos uma separação entre os prefixo, infixo e posfixo com os outros comando de inserção e procura
    // ai depois é só indentificar utilizando o cmd[0] como refência e olhando ou o cmd[2] ou cmd[v], com v dependendo de
    // qual fixo queremos fazer
    while (scanf("%s", cmd) != EOF) {
        if (strcmp(cmd, "I") == 0) {
            scanf(" %c", &letra);
            raiz = inserir(raiz, letra);
        } else if (strcmp(cmd, "P") == 0) {
            scanf(" %c", &letra);
            if (search(raiz, letra)) {
                printf("%c existe\n", letra);
            } else {
                printf("%c nao existe\n", letra);
            }
        } else if (strcmp(cmd, "INFIXA") == 0) {
            int primeiro = 1;
            infixo(raiz, &primeiro);
            printf("\n");
        } else if (strcmp(cmd, "PREFIXA") == 0) {
            int primeiro = 1;
            prefixo(raiz, &primeiro);
            printf("\n");
        } else if (strcmp(cmd, "POSFIXA") == 0) {
            int primeiro = 1;
            posfixo(raiz, &primeiro);
            printf("\n");
        }
    }

    return 0;
}
