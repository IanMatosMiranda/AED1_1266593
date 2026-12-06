// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1201
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50590568
// Tentativa: 3
// Codigo Produzido dia: 06/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>

// Nesse exercicio precisei de ajuda de IA, e gostaria de deixar isso bem claro.
// Algumas recomendações dela foi trocar o printf por putchar para os espaço e otimização menor

// Além disso, ela deu a recomendação de adicionar
// 1. o pool para evitar free e malloc
// 2. Remoção de recursão por soluções iterativas
//   - Inserção
//   - Busca
//   - Remoção
// Além disso algumas outras mudanças, principalmente no antecessor (paiAnt)
// vou explicar o codigo com comentários, mas sem ela talvez teria demorado MUITO mais

// IA Utilizada: Gemini Pro Neon

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No pool[200005];
int poolIdx = 0;

No *criarNo(int valor) {
    No *novo = &pool[poolIdx++]; // Adicionado ao pool em vez de criar um novo Nó com malloc
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

No *inserir(No *raiz, int valor) {
    // Troca o processo recursivo do 1195.c por uma operação iterativa que guarda o endereço por um tempo
    if (raiz == NULL) return criarNo(valor);
    No *atual = raiz;
    while (1) {
        if (valor < atual->valor) {
            if (atual->esq == NULL) {
                atual->esq = criarNo(valor);
                break;
            }
            atual = atual->esq;
        } else if (valor > atual->valor) {
            if (atual->dir == NULL) {
                atual->dir = criarNo(valor);
                break;
            }
            atual = atual->dir;
        } else {
            break;
        }
    }
    return raiz;
}

int buscar(No *raiz, int valor) {
    // Troca o processo recursivo do 1195.c por uma operação iterativa que guarda o endereço por um tempo
    No *atual = raiz;
    while (atual != NULL) {
        if (valor == atual->valor) return 1;
        if (valor < atual->valor) atual = atual->esq;
        else atual = atual->dir;
    }
    return 0;
}

No *remover(No *raiz, int valor) {
    No *pai = NULL;
    No *atual = raiz;

    // Procura o no que tem valor (valor), e guarda na variável atual
    while (atual != NULL && atual->valor != valor) {
        pai = atual;
        if (valor < atual->valor) atual = atual->esq;
        else atual = atual->dir;
    }

    // Caso o valor não esteja na arvore, ele retorna a raiz
    if (atual == NULL) return raiz;

    if (atual->esq != NULL && atual->dir != NULL) {
        No *paiAnt = atual;
        No *ant = atual->esq;
        while (ant->dir != NULL) {
            paiAnt = ant;
            ant = ant->dir;
        }
        atual->valor = ant->valor;
        pai = paiAnt;
        atual = ant;
    }

    // Nesse caso, ele pega o antecessor (maior da subarvore da esquerda), troca com o atual que está mudando e coloca.

    No *filho = (atual->esq != NULL) ? atual->esq : atual->dir;

    if (pai == NULL) {
        return filho;
    }
    if (pai->esq == atual) {
        pai->esq = filho;
    } else {
        pai->dir = filho;
    }

    return raiz;
}

void infixa(No *raiz, int *primeiro) {
    if (raiz == NULL) return;
    infixa(raiz->esq, primeiro);
    if (!(*primeiro)) putchar(' ');
    printf("%d", raiz->valor);
    *primeiro = 0;
    infixa(raiz->dir, primeiro);
}

void prefixa(No *raiz, int *primeiro) {
    if (raiz == NULL) return;
    if (!(*primeiro)) putchar(' ');
    printf("%d", raiz->valor);
    *primeiro = 0;
    prefixa(raiz->esq, primeiro);
    prefixa(raiz->dir, primeiro);
}

void posfixa(No *raiz, int *primeiro) {
    if (raiz == NULL) return;
    posfixa(raiz->esq, primeiro);
    posfixa(raiz->dir, primeiro);
    if (!(*primeiro)) putchar(' ');
    printf("%d", raiz->valor);
    *primeiro = 0;
}

int main() {
    setvbuf(stdout, NULL, _IOFBF, 1 << 20);

    No *raiz = NULL;
    char cmd[15];
    int valor;

    while (scanf("%s", cmd) == 1) {
        if (cmd[1] == '\0') {
            scanf("%d", &valor);
            if (cmd[0] == 'I') {
                raiz = inserir(raiz, valor);
            } else if (cmd[0] == 'P') {
                if (buscar(raiz, valor)) {
                    printf("%d existe\n", valor);
                } else {
                    printf("%d nao existe\n", valor);
                }
            } else if (cmd[0] == 'R') {
                raiz = remover(raiz, valor);
            }
        } else {
            int primeiro = 1;
            if (cmd[0] == 'I') {
                infixa(raiz, &primeiro);
            } else if (cmd[1] == 'R') {
                prefixa(raiz, &primeiro);
            } else {
                posfixa(raiz, &primeiro);
            }
            putchar('\n');
        }
    }

    return 0;
}
