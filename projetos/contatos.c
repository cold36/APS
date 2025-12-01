#include <stdio.h>
#include <stdlib.h> // Para malloc() e NULL
#include <string.h> // Para strncpy() e strcmp()

typedef struct No {
    char nome[50];
    char telefone[20];
    char email[50];
    char endereco[100];
    struct No *proximo;
} Contato;

typedef struct{
    Contato *inicio;
    int tamanho_lista;
} ListaContatos;

// Recebe um PONTEIRO para a lista (para podermos modificá-la)
// e PONTEIROS para as strings de dados (const char* é a forma segura)
void inserirContato(ListaContatos *lista, const char *nome, const char *telefone, const char *email, const char *endereco) {
    Contato *novoContato = malloc(sizeof(Contato));
    if (novoContato == NULL) {
        printf("Erro ao alocar memoria para novo contato.\n");
        return;
    }
    strncpy(novoContato->nome, nome, sizeof(novoContato->nome) - 1);
    strncpy(novoContato->telefone, telefone, sizeof(novoContato->telefone) - 1);
    strncpy(novoContato->email, email, sizeof(novoContato->email) - 1);
    strncpy(novoContato->endereco, endereco, sizeof(novoContato->endereco) - 1);
    novoContato->proximo = lista->inicio;
    lista->inicio = novoContato;
    lista->tamanho_lista++;
}
void imprimirContatos(const ListaContatos *lista) {
    Contato *atual = lista->inicio;
    while (atual != NULL) {
        printf("Nome: %s\n", atual->nome);
        printf("Telefone: %s\n", atual->telefone);
        printf("Email: %s\n", atual->email);
        printf("Endereco: %s\n", atual->endereco);
        printf("-----------------------\n");
        atual = atual->proximo;
    }
}

void removerContato(ListaContatos *lista, const char *nome) {

}

int main() {
    ListaContatos lista;
    lista.inicio = NULL;
    lista.tamanho_lista = 0;
    inserirContato(&lista, "Joao Silva", "123456789", "joao@email.com", "Rua A, 123");
    inserirContato(&lista, "Maria Souza", "987654321", "maria@email.com", "Rua B, 456");
    imprimirContatos(&lista);

    return 0;
}