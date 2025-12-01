#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char nome[50];
    char pista[40];
    No *esquerda;
    No *direita;
} No;

typedef struct NoPista {
    char pista[40];
    NoPista *esquerda;
    NoPista *direita;
} NoPista;

void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

//Funções árvore de mapa
No* criarNo(const char valor[], const char pista[]);
No* criarSala(No *raiz, const char valor[], const char pista[]);
void explorarSalas(No *raiz, NoPista **raizPista);
void liberar(No *raiz);

//Funções árvore de pista
NoPista* criarNoPista(const char valor[]);
NoPista* inserirPista(NoPista *raiz, const char valor[]);
void exibirPistas(NoPista *raiz);
void liberarPistas(NoPista *raiz);


int main() {
    No *raiz = NULL;
    NoPista *raizPista = NULL;

    //Geração do mapa
    raiz = criarSala(raiz, "Hall de Entrada", "Pegadas de lama");
    raiz = criarSala(raiz, "Sala de Estar", "Chave perdida");
    raiz = criarSala(raiz, "Cozinha", "Gaveta perdida");
    raiz = criarSala(raiz, "Biblioteca", "Livro com pagina faltando");
    raiz = criarSala(raiz, "Quarto de Hospedes", "Lencol manchado");

    explorarSalas(raiz, &raizPista);
    
    printf("\n--- Pistas Coletadas ---\n");
    exibirPistas(raizPista);

    liberar(raiz);
    liberarPistas(raizPista);
    return 0;
}

No* criarNo(const char valor[], const char pista[]){
    No *novo = (No*)malloc(sizeof(No)); //Alocação dinâmica;
    if (novo == NULL) {
        printf("Erro ao alocar memoria.\n");
        exit(1);
    }
    strcpy(novo->nome, valor);
    strcpy(novo->pista, pista);

    novo->esquerda = NULL;
    novo->direita = NULL;

    return novo;
}

No* criarSala(No *raiz, const char valor[], const char pista[]) {
    if (raiz == NULL) {
        return criarNo(valor, pista);
    }

    if (strcmp(valor, raiz->nome) < 0) {
        raiz->esquerda = criarSala(raiz->esquerda, valor, pista);
    } else {
        raiz->direita = criarSala(raiz->direita, valor, pista);
    }

    return raiz;
}

void explorarSalas(No *raiz, NoPista **raizPista){
    No* atual = raiz;
    char opcao;

    while (atual != NULL){
        printf("\n[Sala atual: %s]\n", atual->nome);

        *raizPista = inserirPista(*raizPista, atual->pista);
        printf("Pista descoberta: %s\n", atual->pista);
        
        printf("\nPara onde deseja ir?\n");
        if (atual->esquerda != NULL) printf("e. Esquerda\n");
        if (atual->direita != NULL) printf("d. Direita\n");
        if (atual->esquerda == NULL && atual->direita == NULL) printf("Nao ha mais caminhos.\n");
        printf("s. Sair\n");

        scanf(" %c", &opcao);
        limparBufferEntrada();

        if (opcao == 'e' && atual->esquerda != NULL){
            atual = atual->esquerda;
        } else if (opcao == 'd' && atual->direita != NULL){
            atual = atual->direita;
        } else if (opcao == 's') {
            printf("Saindo...\n");
            break;
        } else {
            printf("Opcao invalida. Tente novamente.\n");
        }
    }
}

void liberar(No* raiz) {
    if (raiz != NULL) {
        liberar(raiz->esquerda);
        liberar(raiz->direita);
        free(raiz);
    }   
}

NoPista* criarNoPista(const char valor[]){
    NoPista *novo = (NoPista*)malloc(sizeof(NoPista));
    if (novo == NULL){
        printf("Algo deu errado ao alocar memória da pista.\n");
        exit(2);
    }
    strcpy(novo->pista, valor);

    novo->esquerda = NULL;
    novo->direita = NULL;

    return novo;
}

NoPista* inserirPista(NoPista *raiz, const char valor[]){
    if (raiz == NULL){
        return criarNoPista(valor);
    }

    if (strcmp(raiz->pista, valor) > 0){
        raiz->esquerda = inserirPista(raiz->esquerda, valor);
    } else {
        raiz->direita = inserirPista(raiz->direita, valor);
    }

    return raiz;
}

void exibirPistas(NoPista* raiz){
    if (raiz != NULL){
        exibirPistas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        exibirPistas(raiz->direita);
    }
}

void liberarPistas(NoPista *raiz){
    if (raiz != NULL){
        liberarPistas(raiz->esquerda);
        liberarPistas(raiz->direita);
        free(raiz);
    }
}