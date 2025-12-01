#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct{
    int valores[100];
    int tamanho;
}Heap;

void troca(Heap *heap, int indiceA, int indiceB) {
    if (indiceA < 0 || indiceA >= heap->tamanho || indiceB < 0 || indiceB >= heap->tamanho) {
        printf("Erro: Indice invalido na troca.\n");
        return;
    }
    int temp = heap->valores[indiceA];
    heap->valores[indiceA] = heap->valores[indiceB];
    heap->valores[indiceB] = temp;
}
void inserir(Heap *heap, int valor) {
    if (heap->tamanho >= 100) {
        printf("Erro: Heap cheio.\n");
        return;
    }
    heap->valores[heap->tamanho] = valor;
    heap->tamanho++;
    
    int indiceAtual = heap->tamanho - 1;
    int indicePai = (indiceAtual - 1) / 2;

    while (indiceAtual > 0 && heap->valores[indiceAtual] > heap->valores[indicePai])
    {
        troca(heap, indiceAtual, indicePai);
        indiceAtual = indicePai;
        indicePai = (indiceAtual - 1) / 2;
    }
}



void remover(Heap *heap) {
    if (heap->tamanho == 0) {
        printf("Erro: Heap vazio.\n");
        return;
    }
    heap->valores[0] = heap->valores[heap->tamanho - 1];
    heap->tamanho--;
    
    int indiceAtual = 0;

    while ((2 * indiceAtual + 1) < heap->tamanho)
    {
        int indiceFilho = 2 * indiceAtual + 1;
        if (indiceFilho + 1 < heap->tamanho && heap->valores[indiceFilho] < heap->valores[indiceFilho + 1]) {
            indiceFilho++;
        }
        if (heap->valores[indiceAtual] >= heap->valores[indiceFilho]) {
            break;
        }
        troca(heap, indiceAtual, indiceFilho);
        indiceAtual = indiceFilho;
    }
    
}

void mostrarHeap(Heap *heap) {
    if (heap->tamanho == 0) {
        printf("Heap vazio.\n");
        return;
    }
    printf("Elementos na Heap: ");
    for (int i = 0; i < heap->tamanho; i++) {
        printf("%d ", heap->valores[i]);
    }
    printf("\n");
}

int main() {
    Heap minhaHeap;
    minhaHeap.tamanho = 0;
int opcao;
    char bufferopcao[10];

    do{
        printf("Menu de opções:\n");
        printf("1. Exibir\n");
        printf("2. Inserir\n");
        printf("3. Remover\n");
        printf("4. Sair\n");
        if(!fgets(bufferopcao, 10, stdin)) {
            printf("Erro na leitura da entrada.\n");
            continue;
        }
        opcao = atoi(bufferopcao);
        switch(opcao) {
            case 1:
                mostrarHeap(&minhaHeap);
                break;
            case 2:
                printf("Digite um valor para inserir: ");
                int valor;
                if (scanf("%d", &valor) != 1) {
                    printf("Erro na leitura do valor.\n");
                    continue;
                }
                inserir(&minhaHeap, valor);
                break;
            case 3:
                remover(&minhaHeap);
                break;
            case 4:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 4);

    return 0;
}