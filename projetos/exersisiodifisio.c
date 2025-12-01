#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    char titulo[50];
    char autor [50];
} Livro;

typedef struct 
{
    Livro *ponteiro;//o ponteiro não precisa ser um int na verdade o ponteiro que diz o tipo de variavel que o array irá permitir
    int tamanho;
    int capacidade;
}Biblioteca;

void inicializarBiblioteca(Biblioteca *b, int capacidade) {
    b->ponteiro = malloc(capacidade*sizeof(Livro));
    b->tamanho = 0;
    b->capacidade = capacidade;

}

void liberarBiblioteca(Biblioteca *b){
    free(b->ponteiro);
}

void adcionarLivro(Biblioteca *b, Livro livroNovo){
    if(b->tamanho == b->capacidade){
        int novaCapacidade = b->capacidade * 2;
        b->ponteiro = realloc(b->ponteiro, novaCapacidade * sizeof(Livro));
        b->capacidade=novaCapacidade;
    }
    b->ponteiro[b->tamanho] = livroNovo;
    b->tamanho++;
}

Livro* buscarPorTitulo(Biblioteca *b, const char* titulo){
    for(int i = 0; i < b->tamanho; i++){
        if(strcmp(b->ponteiro[i].titulo, titulo) == 0){
            return &b->ponteiro[i];
        }
    }

    return NULL;
}