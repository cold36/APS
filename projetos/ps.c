typedef struct Pessoa
{
    char nome[30];
    int idade;
};

void mostrarPessoa(struct Pessoa p){
    printf("Nome: %s, Idade: %d",p.nome,p.idade);
}

void envelhecer(struct Pessoa*p){
    p->idade++; //por que não p.idade++/
}

int main(){
    struct Pessoa p1 = {"Ana", 30};
    mostrarPessoa(p1);
    envelhecer(&p1); // por que o &?
    mostrarPessoa(p1);

    return 0;
}