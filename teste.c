#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int ID_Produto;
    char Nome_Produto[50];
    int Quantidade_Estoque;
    float Preco_Unitario;
    char Categoria[30];
} Produto;

void mostrarproduto(Produto p) {    
            printf("Produto: ID=%d, Nome=%s, Quantidade=%d, Preco=%.2f, Categoria=%s\n",
               p.ID_Produto,
               p.Nome_Produto,
               p.Quantidade_Estoque,
               p.Preco_Unitario,
               p.Categoria);
}

void mostrarEnderecoMemoria(Produto p) {
    printf("Endereço de memória de 'p': %p\n", (void *)&p);
}

void buscarPorID(Produto estoque[], int total, int id) {
    for (int i = 0; i < total; i++) {
        if (estoque[i].ID_Produto == id) {
            mostrarproduto(estoque[i]);
            return;
        }
    }
    printf("Produto com ID %d não encontrado.\n", id);
}

void buscaPorCategoria(Produto estoque[], int total, const char *categoriabuscada){
    int produtosEncontrados = 0;
    for (int i = 0; i < total; i++){
        if(strcmp(estoque[i].Categoria, categoriabuscada)== 0){
            mostrarproduto(estoque[i]);
            produtosEncontrados++;
        }
    }
    if (produtosEncontrados == 0) {
        printf("Nenhum produto encontrado na categoria %s.\n", categoriabuscada);
    }
}

Produto ordenarprodutos(Produto p[], int total, char criterio[]){
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            int deveTrocar = 0;
            if (strcmp(criterio, "Nome") == 0) {
                if (strcmp(p[j].Nome_Produto, p[j + 1].Nome_Produto) > 0) {
                    deveTrocar = 1;
                }
            } else if (strcmp(criterio, "Preco") == 0) {
                if (p[j].Preco_Unitario > p[j + 1].Preco_Unitario) {
                    deveTrocar = 1;
                }
            } else if (strcmp(criterio, "Quantidade") == 0) {
                if (p[j].Quantidade_Estoque > p[j + 1].Quantidade_Estoque) {
                    deveTrocar = 1;
                }
            }
            if (deveTrocar) {
                Produto temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
    return *p;

}

int main() {
    FILE *arquivo = fopen("testecoi.csv", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }
    char linha[256];
    fgets(linha, sizeof(linha), arquivo);

    int campos = 0;
    Produto estoque[20]; // array para armazenar os produtos

    while (fgets(linha, sizeof(linha), arquivo) != NULL){
        Produto novoProduto = {0};

        linha[strcspn(linha, "\n")] = '\0';
        char *campo = strtok(linha, ",");
        int i = 0;

        while (campo != NULL){
            switch (i)
            {
            case 0:novoProduto.ID_Produto = atoi(campo);break;
            case 1:strncpy(novoProduto.Nome_Produto, campo, sizeof(novoProduto.Nome_Produto));break;
            case 2:novoProduto.Quantidade_Estoque = atoi(campo);break;
            case 3:novoProduto.Preco_Unitario = atof(campo);break;
            case 4:strncpy(novoProduto.Categoria, campo, sizeof(novoProduto.Categoria));break;
            }
            campo = strtok(NULL, ",");
            i++;
            
        }
    estoque[campos] = novoProduto; // armazena o produto no array

    campos++;
    }
    fclose(arquivo);
    for(int j = 0; j < campos; j++) {mostrarproduto(estoque[j]);  printf("\n");}
    
    buscarPorID(estoque, campos, 102);
    buscarPorID(estoque, campos, 999); // ID inexistente
    buscaPorCategoria(estoque, campos, "Escritório");
    return 0;
}