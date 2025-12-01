#include <stdio.h>
#include <stdlib.h>

struct MeuArray
{
    int *ponteiro;
    int tamanho;
    int capacidade;
};

void inicializarArray(struct MeuArray *a){
    a->ponteiro = malloc(10 * sizeof(int));
    a->tamanho = 0;
    a->capacidade = 10;
}

void adcionarElemento(struct MeuArray *a,int valor){
    if (a->tamanho == a->capacidade){
        int novaCapacidade = a->capacidade * 2;
        a->ponteiro = realloc(a->ponteiro, novaCapacidade * sizeof(int));
        a->capacidade = novaCapacidade;
        printf("Array redimensionado para %d elementos!\n", novaCapacidade);
    }

    a->ponteiro[a->tamanho] = valor;
    a->tamanho++;
}

void liberarArray(struct MeuArray *a){
    free(a->ponteiro);
}

int main(){
    struct MeuArray arr;
    inicializarArray(&arr); 
    for (int i = 0; i < 20; i++) {
        adcionarElemento(&arr, i * 10); 
        printf("Adicionado %d. Tamanho atual: %d\n", i * 10, arr.tamanho);
    }
    
    liberarArray(&arr);

    return 0;
}