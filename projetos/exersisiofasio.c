#include <stdio.h>
#include <string.h> // <-- Adicione esta linha
struct Retangulo
{
    int largura;
    int altura;
};

struct Pessoa{char nome[50]; int idade;};

int calculArea(struct Retangulo r){
    printf("Area: %d\n",r.altura * r.largura);
}

struct Pessoa criarPessoa(const char* nome, int idade){
    struct Pessoa p;
    strcpy(p.nome,nome);
    p.idade = idade;
    return p;
}

void trocarPessoas(struct Pessoa *p1,struct Pessoa *p2){
    struct Pessoa temp = *p2;
    *p2 = *p1;
    *p1 = temp;
    
}

int main(){
    struct Retangulo r1 = {10,35};
    calculArea(r1);

    struct Pessoa p1 = criarPessoa("Carlos",42);
    struct Pessoa p2 = criarPessoa("Carlaos",47);

    printf("Nomep1: %s\n",p1.nome);
    printf("Idadep1: %d\n",p1.idade);
    printf("Nomep2: %s\n",p2.nome);
    printf("Idadep2: %d\n",p2.idade);

    trocarPessoas(&p1,&p2);
    printf("Nomep1: %s\n",p1.nome);
    printf("Idadep1: %d\n",p1.idade);
    printf("Nomep2: %s\n",p2.nome);
    printf("Idadep2: %d\n",p2.idade);


    return 0;
}