#include <stdio.h>
#include <stdlib.h>

typedef struct No{
    char dado;
    struct No *anterior;
    struct No *proximo;
}no;

typedef struct Estrutura{
    no *inicio;
    no *fim;
}est;

est* criarDeque(){
    est *deque = (est*)malloc(sizeof(est));
    deque->inicio = NULL;
    deque->fim = NULL;
    return deque;
}

no* criarNo(char valor){
    no *novo = (no*)malloc(sizeof(no));
    novo->dado = valor;
    novo->anterior = NULL;
    novo->proximo = NULL;
    return novo;
}

int listaVazia(est* deque){
    return(deque->inicio == NULL);
}

void inserirNoInicio(est* deque, char valor){
    no* inicio = deque->inicio;
    no* novo = criarNo(valor);
    if(listaVazia(deque)){
        deque->inicio = novo;
        deque->fim = novo;
    }else{
        inicio->anterior = novo;
        novo->proximo = inicio;
        deque->inicio = novo;
    }
}

void inserirNoFinal(est* deque, char valor){
    no* novo = criarNo(valor);
    if(listaVazia(deque)){
        deque->inicio = novo;
        deque->fim = novo;
    }else{
        deque->fim->proximo = novo;
        novo->anterior = deque->fim;
        deque->fim = novo;
    }
}

void exibirDeque(est* deque){
    no* atual = deque->inicio;
    printf("Deque: ");
    while(atual != NULL){
        printf("%d ", atual->dado);
        atual = atual->proximo;
    }
}

void retirarCauda(est* deque){
    if(listaVazia(deque)){
        printf("Lista vazia.");
        return;
    }
    
    no* cauda = deque->fim;
    
    if(deque->inicio == deque->fim){
        deque->inicio = NULL;
        deque->fim = NULL;
        free(cauda);           
    }else{
        no* novaCauda = cauda->anterior;
        novaCauda->proximo = NULL;
        deque->fim = novaCauda;
        free(cauda);
    }
}

void retirarCabeca(est* deque){
    no* cabeca = deque->inicio;
    if(listaVazia(deque)){
        printf("Lista vazia.");
        return;
    }
    
    if(deque->inicio == deque->fim){
        deque->inicio = NULL;
        deque->fim = NULL;
        free(cabeca);
    }else{
        no* novaCabeca = cabeca->proximo;
        novaCabeca->anterior = NULL;
        deque->inicio = novaCabeca;
        free(cabeca);
    }
}

void liberarDeque(est* deque){
    if(listaVazia(deque)){
        free(deque);
        return;
    }
    
    no* atual = deque->inicio;
    while(atual != NULL){
        no* aux = atual;
        atual = atual->proximo;
        free(aux);
    }
    free(deque);
}

int ehSimetrico(est* deque){
    if(listaVazia(deque)){
        return 1;
    }
    
    est* contrario = criarDeque();
    no* atual = deque->inicio;
    
    
    while(atual !=NULL){
       inserirNoInicio(contrario, atual->dado);
       atual = atual->proximo;
    }
    
    no* atual1 = deque->inicio;
    no* atual2 = contrario->inicio;
    while(atual1 != NULL && atual2 != NULL){
        if(atual1->dado != atual2->dado){
            liberarDeque(contrario);
            return 0;
        }
        atual1 = atual1->proximo;
        atual2 = atual2->proximo;
    }
    liberarDeque(contrario);
    return 1;
}

int main()
{
    

    return 0;
}
