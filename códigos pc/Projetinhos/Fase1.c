/*
    Sistema de Gerenciamento de Biblioteca (SGB) - Fase 1
    Autor: Felipe Lima Rodrigues
    Matricula: 25103519
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIVROS 50

void mostrarMenu(void);
void lerString(char *str, int tamanho);

void inserirLivro(char titulos[][80],
                  char autores[][50],
                  char codigos[][20],
                  int anos[],
                  int *qtd);

void listarLivros(char titulos[][80],
                  char autores[][50],
                  char codigos[][20],
                  int anos[],
                  int qtd);

int buscarPorTitulo(char titulos[][80],
                    int qtd,
                    const char *busca);

void buscarLivro(char titulos[][80],
                 char autores[][50],
                 char codigos[][20],
                 int anos[],
                 int qtd);

void editarLivro(char titulos[][80],
                 char autores[][50],
                 char codigos[][20],
                 int anos[],
                 int qtd);

void excluirLivro(char titulos[][80],
                  char autores[][50],
                  char codigos[][20],
                  int anos[],
                  int *qtd);

int main(void)
{
    char titulos[MAX_LIVROS][80];
    char autores[MAX_LIVROS][50];
    char codigos[MAX_LIVROS][20];
    int anos[MAX_LIVROS];
    int contador_livros = 0;
    int opcao;

    for (int i = 0; i < MAX_LIVROS; i++)
    {
        titulos[i][0] = '\0';
        autores[i][0] = '\0';
        codigos[i][0] = '\0';
        anos[i] = 0;
    }

    do
    {
        mostrarMenu();
        printf("Digite sua opcao: ");
        if (scanf("%d", &opcao) != 1)
        {

            while (getchar() != '\n')
                ;
            opcao = 0;
        }
        getchar();

        switch (opcao)
        {
        case 1:
            inserirLivro(titulos, autores, codigos, anos, &contador_livros);
            break;
        case 2:
            listarLivros(titulos, autores, codigos, anos, contador_livros);
            break;
        case 3:
            buscarLivro(titulos, autores, codigos, anos, contador_livros);
            break;
        case 4:
            editarLivro(titulos, autores, codigos, anos, contador_livros);
            break;
        case 5:
            excluirLivro(titulos, autores, codigos, anos, &contador_livros);
            break;
        case 6:
            printf("Encerrando o sistema...\n");
            break;
        default:
            printf("Opcao invalida.\n");
            break;
        }

        printf("\n");

    } while (opcao != 6);

    return 0;
}

void mostrarMenu(void)
{
    printf("Menu para o Gerenciamento da Biblioteca da UFPel\n");
    printf("Escolha uma opcao para interagir com o nosso sistema:\n");
    printf("1. Inserir um livro\n");
    printf("2. Listar livros do acervo\n");
    printf("3. Buscar por um livro\n");
    printf("4. Editar um livro\n");
    printf("5. Excluir um livro\n");
    printf("6. Sair\n");
}

void lerString(char *str, int tamanho)
{
    if (fgets(str, tamanho, stdin) != NULL)
    {

        size_t len = strlen(str);
        if (len > 0 && str[len - 1] == '\n')
            str[len - 1] = '\0';
    }
}

void inserirLivro(char titulos[][80],
                  char autores[][50],
                  char codigos[][20],
                  int anos[],
                  int *qtd)
{
    if (*qtd >= MAX_LIVROS)
    {
        printf("Nao e possivel adicionar mais livros. Acervo Lotado.\n");
        return;
    }

    printf("\n--- Inserir Livro ---\n");
    printf("Titulo: ");
    lerString(titulos[*qtd], 80);

    printf("Autor: ");
    lerString(autores[*qtd], 50);

    printf("Codigo: ");
    lerString(codigos[*qtd], 20);

    printf("Ano de publicacao: ");
    scanf("%d", &anos[*qtd]);
    getchar();

    (*qtd)++;

    printf("Livro inserido com sucesso.\n");
}

void listarLivros(char titulos[][80],
                  char autores[][50],
                  char codigos[][20],
                  int anos[],
                  int qtd)
{
    printf("\n--- Lista de Livros ---\n");

    if (qtd == 0)
    {
        printf("Nao ha livros no acervo.\n");
        return;
    }

    for (int i = 0; i < qtd; i++)
    {
        printf("Registro %d:\n", i);
        printf("Titulo : %s\n", titulos[i]);
        printf("Autor  : %s\n", autores[i]);
        printf("Codigo : %s\n", codigos[i]);
        printf("Ano    : %d\n", anos[i]);
        printf("\n");
    }
}

int buscarPorTitulo(char titulos[][80],
                    int qtd,
                    const char *busca)
{
    for (int i = 0; i < qtd; i++)
    {
        if (strcmp(titulos[i], busca) == 0)
            return i;
    }
    return -1;
}

void buscarLivro(char titulos[][80],
                 char autores[][50],
                 char codigos[][20],
                 int anos[],
                 int qtd)
{
    char tituloBusca[80];

    printf("\n--- Buscar por Titulo ---\n");
    if (qtd == 0)
    {
        printf("Nao ha livros no acervo.\n");
        return;
    }

    printf("Informe o titulo a ser buscado: ");
    lerString(tituloBusca, 80);

    int idx = buscarPorTitulo(titulos, qtd, tituloBusca);

    if (idx == -1)
    {
        printf("Titulo nao encontrado.\n");
    }
    else
    {
        printf("Livro encontrado (Registro %d):\n", idx);
        printf("  Titulo : %s\n", titulos[idx]);
        printf("  Autor  : %s\n", autores[idx]);
        printf("  Codigo : %s\n", codigos[idx]);
        printf("  Ano    : %d\n", anos[idx]);
    }
}

void editarLivro(char titulos[][80],
                 char autores[][50],
                 char codigos[][20],
                 int anos[],
                 int qtd)
{
    char tituloBusca[80];
    int opcao, idx;

    printf("\n--- Editar Livro ---\n");
    if (qtd == 0)
    {
        printf("Nao ha livros no acervo.\n");
        return;
    }

    printf("Informe o titulo do livro que deseja editar: ");
    lerString(tituloBusca, 80);

    idx = buscarPorTitulo(titulos, qtd, tituloBusca);

    if (idx == -1)
    {
        printf("Titulo nao encontrado.\n");
        return;
    }

    printf("Livro encontrado (Registro %d):\n", idx);
    printf("  1. Editar Titulo\n");
    printf("  2. Editar Autor\n");
    printf("  3. Editar Codigo\n");
    printf("  4. Editar Ano\n");
    printf("Escolha o campo para editar: ");
    if (scanf("%d", &opcao) != 1)
    {
        while (getchar() != '\n')
            ;
        printf("Opcao invalida.\n");
        return;
    }
    getchar();

    switch (opcao)
    {
    case 1:
        printf("Novo titulo: ");
        lerString(titulos[idx], 80);
        break;
    case 2:
        printf("Novo autor: ");
        lerString(autores[idx], 50);
        break;
    case 3:
        printf("Novo codigo: ");
        lerString(codigos[idx], 20);
        break;
    case 4:
        printf("Novo ano: ");
        scanf("%d", &anos[idx]);
        getchar();
        break;
    default:
        printf("Opcao invalida.\n");
        return;
    }

    printf("Alteracao Concluida.\n");
}

void excluirLivro(char titulos[][80],
                  char autores[][50],
                  char codigos[][20],
                  int anos[],
                  int *qtd)
{
    char tituloBusca[80];

    printf("\n--- Excluir Livro ---\n");
    if (*qtd == 0)
    {
        printf("Nao ha livros no acervo.\n");
        return;
    }

    printf("Informe o titulo do livro a ser excluido: ");
    lerString(tituloBusca, 80);

    int idx = buscarPorTitulo(titulos, *qtd, tituloBusca);

    if (idx == -1)
    {
        printf("Titulo nao encontrado.\n");
        return;
    }

    for (int i = idx; i < (*qtd) - 1; i++)
    {
        strcpy(titulos[i], titulos[i + 1]);
        strcpy(autores[i], autores[i + 1]);
        strcpy(codigos[i], codigos[i + 1]);
        anos[i] = anos[i + 1];
    }

    (*qtd)--;

    printf("Livro excluido e acervo reorganizado.\n");
}