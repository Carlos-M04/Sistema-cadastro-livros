// PROJETO FINAL (AV2)
// Disciplina: Coding
//Professora: Samara
//Aluno: Carlos Miguel Rego Machado
//Matricula: 04179238

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura dos livros
struct Livro {
    int codigo;
    char titulo[100];
    char autor[100];
    int ano;
    float preco;
};

// Prototipos das funcoes
void cadastrarLivro(struct Livro **livros, int *quantidade, int *capacidade);
int aumentarVetor(struct Livro **livros, int *capacidade);
void listarLivros(struct Livro livros[], int quantidade);
void buscarLivro(struct Livro livros[], int quantidade);
void editarLivro(struct Livro livros[], int quantidade);
void removerLivro(struct Livro livros[], int *quantidade);
// Funcao principal
int main() {

    // Variaveis do sistema
    struct Livro *livros = NULL;
    int quantidade = 0;
    int capacidade = 2;
    int opcao;

    // Alocacao inicial de memoria
    livros = malloc(capacidade * sizeof(struct Livro));
    if (livros == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    // Tela principal
    do {
        printf("\n=================================\n");
        printf("   SISTEMA DE CADASTRO DE LIVROS\n");
        printf("=================================\n");

        printf("1 - Cadastrar livro\n");
        printf("2 - Listar livros\n");
        printf("3 - Buscar livro\n");
        printf("4 - Editar livro\n");
        printf("5 - Remover livro\n");
        printf("0 - Sair\n");

        printf("\nEscolha uma opcao: ");
        if (scanf("%d", &opcao)!=1){
            printf("\nNao e permitido letras, apenas numero! Digite um numero.\n");
            while (getchar()!='\n');
            opcao = -1;
        }

        switch (opcao) {

            case 1:
                cadastrarLivro(&livros, &quantidade, &capacidade);
                break;

            case 2:
                listarLivros(livros, quantidade);
                break;

            case 3:
                buscarLivro(livros, quantidade);
                break;

            case 4:
                editarLivro(livros, quantidade);
                break;

            case 5:
                removerLivro(livros, &quantidade);
                break;

            case 0:
                printf("\nEncerrando o sistema...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    // Liberacao da memoria
    free(livros);

    return 0;
}

// Funcao para aumentar a capacidade do vetor
int aumentarVetor(struct Livro **livros, int *capacidade) {

    int novaCapacidade = *capacidade * 2;

    struct Livro *novoVetor;

    novoVetor = realloc(*livros, novaCapacidade * sizeof(struct Livro));

    if (novoVetor == NULL) {
        printf("\nErro ao aumentar a memoria!\n");
        return 0;
    }

    *livros = novoVetor;
    *capacidade = novaCapacidade;

    return 1;
}

// 1. Funcao para cadastrar livros
void cadastrarLivro(struct Livro **livros, int *quantidade, int *capacidade) {

    struct Livro novoLivro;
    int i;

    // Verifica se o vetor esta cheio
    if (*quantidade == *capacidade) {

        if (aumentarVetor(livros, capacidade) == 0) {
            return;
        }
    
    }


    printf("\n===== CADASTRO DE LIVRO =====\n");

    printf("Codigo: ");

    if (scanf("%d", &novoLivro.codigo) != 1) {
        printf("Codigo invalido!\n");

        while (getchar() != '\n');
        return;
    }
    // Verifica se o codigo ja esta cadastrado
    for (i=0;i<*quantidade;i++){
        if ((*livros)[i].codigo == novoLivro.codigo){
    printf("\nEsse codigo ja esta cadastrado!\n");
    return;
        }
    }
    getchar();

    printf("Titulo: ");
    fgets(novoLivro.titulo, 100, stdin);
    novoLivro.titulo[strcspn(novoLivro.titulo, "\n")] = '\0';

    printf("Autor: ");
    fgets(novoLivro.autor, 100, stdin);
    novoLivro.autor[strcspn(novoLivro.autor, "\n")] = '\0';

    printf("Ano de publicacao: ");

   if (scanf("%d", &novoLivro.ano) != 1 || novoLivro.ano <= 0) {
    printf("Ano invalido! Digite um ano maior que zero.\n");
        while (getchar() != '\n');
        return;
   }

    printf("Preco: R$ ");

    if (scanf("%f", &novoLivro.preco) != 1 || novoLivro.preco < 0) {
    printf("Preço invalido! Digite um valor positivo.\n");
    while (getchar() != '\n');
    return;
}

    // Armazena o livro no vetor
    (*livros)[*quantidade] = novoLivro;
    (*quantidade)++;
    printf("\nLivro cadastrado com sucesso!\n");
}

//2. Funcao para listar os livros cadastrados
    void listarLivros(struct Livro livros[], int quantidade) {
    int i;
        printf("\n===== LIVROS CADASTRADOS =====\n");
        if (quantidade == 0) {
        printf("Nenhum livro cadastrado!\n");
        return;
        }
    for (i = 0; i < quantidade; i++) {
        printf("\nCodigo: %d\n", livros[i].codigo);
        printf("Titulo: %s\n", livros[i].titulo);
        printf("Autor: %s\n", livros[i].autor);
        printf("Ano de publicacao: %d\n", livros[i].ano);
        printf("Preco: R$ %.2f\n", livros[i].preco);
        printf("-----------------------------\n");
    }
}

//3. Funcao para buscar livros pelo codigo
void buscarLivro(struct Livro livros[], int quantidade) {
    int codigo;
    int i;
    int encontrado = 0;
        printf("\n===== BUSCAR LIVRO =====\n");
        if (quantidade == 0) {
        printf("Nenhum livro cadastrado!\n");
        return;
    }

        printf("Digite o codigo do livro: ");

        if (scanf("%d", &codigo) != 1) {
        printf("Codigo invalido!\n");
        while (getchar() != '\n');
        return;
    }
    
    for (i = 0; i < quantidade; i++) {

        if (livros[i].codigo == codigo) {
        printf("\n===== LIVRO ENCONTRADO =====\n");
        printf("Codigo: %d\n", livros[i].codigo);
        printf("Titulo: %s\n", livros[i].titulo);
        printf("Autor: %s\n", livros[i].autor);
        printf("Ano de publicacao: %d\n", livros[i].ano);
        printf("Preco: R$ %.2f\n", livros[i].preco);
    encontrado = 1;
        break;
        }
    }
        if (encontrado == 0) {
        printf("\nLivro nao encontrado!\n");
    }
}

//4. Funcao para editar livros
void editarLivro(struct Livro livros[], int quantidade) {

    int codigo;
    int i;

    printf("\n===== EDITAR LIVRO =====\n");

    if (quantidade == 0) {
        printf("Nenhum livro cadastrado!\n");
        return;
    }

    printf("Digite o codigo do livro: ");

    if (scanf("%d", &codigo) != 1) {
        printf("Codigo invalido!\n");
        while (getchar() != '\n');
        return;
    }

    getchar();

    for (i = 0; i < quantidade; i++) {

        if (livros[i].codigo == codigo) {

            printf("\n===== EDITANDO LIVRO =====\n");

            printf("Novo titulo: ");
            fgets(livros[i].titulo, 100, stdin);
            livros[i].titulo[strcspn(livros[i].titulo, "\n")] = '\0';

            printf("Novo autor: ");
            fgets(livros[i].autor, 100, stdin);
            livros[i].autor[strcspn(livros[i].autor, "\n")] = '\0';

            printf("Novo ano de publicacao: ");

            if (scanf("%d", &livros[i].ano) != 1) {
                printf("Ano invalido!\n");
                while (getchar() != '\n');
                return;
            }

            printf("Novo preco: R$ ");

            if (scanf("%f", &livros[i].preco) != 1) {
                printf("Preco invalido!\n");
                while (getchar() != '\n');
                return;
            }

            printf("\nLivro editado com sucesso!\n");
            return;
        }
    }

    printf("\nLivro nao encontrado!\n");
}

//5. Remover livros
void removerLivro(struct Livro livros[], int *quantidade){
    int codigo;
    int i;
    int j;
    
    printf("\n===== REMOVER LIVRO =====\n");
    if (*quantidade == 0){
        printf("Nenhum livro cadastrado!\n");
        return;
    }
    printf("Digite o codigo do livro: ");
    if (scanf("%d", &codigo)!=1){
        printf("Codigo invalido!\n");
        while (getchar()!='\n');
        return;
    }
    for (i=0;i<*quantidade;i++){
        if (livros[i].codigo == codigo){
            
            //Esta funcao organiza os livros depois da remoçao
            for (j=i; j<*quantidade-1; j++){
                livros[j] = livros[j+1];
            }
            (*quantidade)--;
            printf("\nLivro removido com sucesso!\n");
            return;
        }
    }
    printf("\nLivro nao encontrado!\n");
}
        
    