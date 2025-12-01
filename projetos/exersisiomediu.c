#include <stdio.h>
#include <stdlib.h>
/*
typedef struct 
{
    float *ponteiro;//o ponteiro não precisa ser um int na verdade o ponteiro que diz o tipo de variavel que o array irá permitir
    int tamanho;
    int capacidade;
}MeuArrayFloat;

void inicializarArray(MeuArrayFloat *a){
    a->ponteiro = malloc(10*sizeof(float));
    a->tamanho = 0;
    a->capacidade = 10;
}

void adcionarElemento(MeuArrayFloat *a, float valor){
    if(a-> tamanho == a->capacidade){
        int novaCapacidade = a->capacidade *2;
        a->ponteiro = realloc(a->ponteiro, novaCapacidade * sizeof(float));
        a->capacidade = novaCapacidade;
        printf("Array redimensionado para %d elementos!\n", novaCapacidade);
    }

    a->ponteiro[a->tamanho] = valor;
    a->tamanho++;

}

void liberarArray(MeuArrayFloat *a){
    free(a->ponteiro);
}

int main(){
    MeuArrayFloat arr;
    char numero[10];
    float numerof;
    inicializarArray(&arr); 
    printf("adcione numeros ao array(-1 para parar)");
    while (1){
        printf("numero: ");
        if(!fgets(numero, 10, stdin)){
            break;
        }
        numero[strcspn(numero,"\n")] = 0;
        if(strcmp(numero,"-1") == 0){
            break;
        }
        numerof = atof(numero);
        adcionarElemento(&arr,numerof);
        printf("Adicionado %.2f. Tamanho atual: %d\n", numerof, arr.tamanho);
        
    };
    
    liberarArray(&arr);

    return 0;
}*/
typedef struct 
{   int *ponteiro;
    int tamanho;
    int capacidade;
}MinhaPilha;

void inicializarPilha(MinhaPilha *p){
    p->ponteiro = malloc(10 * sizeof(int));
    p->tamanho = 0;
    p->capacidade = 10;
}

void push(MinhaPilha *p,int valor){
    if(p->tamanho == p->capacidade){
        int novaCapacidade = p->capacidade*2;
        p->ponteiro = realloc(p->ponteiro,novaCapacidade*sizeof(int));
        p->capacidade = novaCapacidade;
        printf("Pilha redimensionada para: %d",novaCapacidade);
    }
    p->ponteiro[p->tamanho] = valor;
    p->tamanho++;
}

int pop(MinhaPilha *p){
    if(p->tamanho == 0){
        printf("Pilha vazia");
        return -1;
    }
    p->tamanho--; 
    
    return p->ponteiro[p->tamanho];   
}

void liberarPilha(MinhaPilha *p){
    free(p->ponteiro);
}