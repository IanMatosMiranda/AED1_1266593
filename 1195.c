// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1195
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50579452
// Tentativa: 4
// Codigo Produzido dia: 03/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

// Vou comentar esse código pois foi o mais complicado até agora.

#include <stdio.h>

// Estrutura da árvore dessa forma e não em vetor pois ele estoura a memória (por isso foi a 4a tentativa)
typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No* criarNo(int valor) {
    No *novo = malloc(sizeof(No));
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

// Função recursiva que insere um nó com valor até achar um NULL e cria ele naquela posição
No* inserir(No *raiz, int valor) {
    if (raiz == NULL) {
        return criarNo(valor); // NULL -> Cria a folha
    }
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor); // Se é menor ele vira filho da esquerda
    } else {
        raiz->dir = inserir(raiz->dir, valor); // Se é maior ele vira filho da direita
    }

    // A recursividade funciona pois é a árvore pode ser dividida em sub-árvores
    return raiz;
}

// Prefixo pega a raiz, mostra o nó atual, percorre a sub árvore da esquerda recursivamente, ai percorre a sub árvore da direita recursivamente
void prefixo(No *raiz) {
    if (raiz == NULL) return;
    printf(" %d", raiz->valor);
    prefixo(raiz->esq);
    prefixo(raiz->dir);
}

// Infixo Vai do filho mais a esquerda (menor), e vai mostrando, se houver filho da direita ele trata como uma subárvore e faz o mesmo processo
void infixo(No *raiz) {
    if (raiz == NULL) return;
    infixo(raiz->esq);
    printf(" %d", raiz->valor);
    infixo(raiz->dir); // Imprime os nós da direita por ultimo
    // O resultado é a árvore em ordem crescente.
}

// Imprime o filho da esquerda, imprime o da direita e volta para a raiz.
void posfixo(No *raiz) {
    if (raiz == NULL) return;
    posfixo(raiz->esq);
    posfixo(raiz->dir);
    printf(" %d", raiz->valor);
}

// Dá free em toda a árvore de raiz informada recursivamente.
void liberar(No *raiz) {
    if (raiz == NULL) return;
    liberar(raiz->esq);
    liberar(raiz->dir);
    free(raiz);
}

int main() {
    int c, n, valor;
    scanf("%d", &c);

    for (int i = 1; i <= c; i++) {
        scanf("%d", &n);
        No *raiz = NULL;

        for (int j = 0; j < n; j++) {
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        }

        printf("Case %d:\n", i);

        printf("Pre.:");
        prefixo(raiz);
        printf("\n");

        printf("In..:");
        infixo(raiz);
        printf("\n");

        printf("Post:");
        posfixo(raiz);
        printf("\n\n");

        liberar(raiz);
    }

    return 0;
}
