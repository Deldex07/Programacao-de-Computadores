/*
    Sistema de Gerenciamento de Biblioteca (SGB) - Fase 2
    Autor: Felipe Lima Rodrigues
    Matricula: 25103519
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Livro
{
    char titulo[80];
    char autor[50];
    char codigo[20];
    int ano;
    struct Livro *proximo;
} Livro;

int menu(void);
struct Livro *cria(void);
int lerString(char *str, int tamanho);
void insere(struct Livro *p);
void listar(struct Livro *p);
Livro *buscar(struct Livro *p, char *titulo);
void editar(struct Livro *p);
void excluir(struct Livro *p);
void exportar(struct Livro *p);
void carregar(struct Livro *p);
void liberar(struct Livro *p);
void menuBuscar(struct Livro *p);

int main()
{
    struct Livro *cat;
    int opcao;
    cat = cria();
    carregar(cat);

    for (;;)
    {
        opcao = menu();

        switch (opcao)
        {
        case 1:
            insere(cat);
            break;
        case 2:
            listar(cat);
            break;
        case 3:
            menuBuscar(cat);
            break;
        case 4:
            editar(cat);
            break;
        case 5:
            excluir(cat);
            break;
        case 6:
            exportar(cat);
            break;
        case 7:
            liberar(cat);
            exit(0);
            break;
        default:
            printf("Opcao invalida!\n");
        }
    };

    return 0;
}

struct Livro *cria(void)
{
    struct Livro *head = (struct Livro *)malloc(sizeof(struct Livro));
    head->proximo = NULL;
    return head;
}

int menu(void)
{
    int op;
    printf("\n--- Sistema de Gerenciamento de Biblioteca ---\n");
    printf("1 - Inserir livro\n");
    printf("2 - Listar livros\n");
    printf("3 - Buscar livro\n");
    printf("4 - Editar informacoes de um livro\n");
    printf("5 - Excluir um livro\n");
    printf("6 - Exportar catalogo\n");
    printf("7 - Sair\n");
    printf("Escolha uma opcao: ");
    if (scanf("%d", &op) != 1)
    {
        while (getchar() != '\n')
            ;
        return -1;
    }
    getchar();
    return op;
}

int lerString(char *str, int tamanho)
{
    if (fgets(str, tamanho, stdin) == NULL)
    {
        str[0] = '\0';
        return 0;
    }
    str[strcspn(str, "\n")] = '\0';
    return (int)strlen(str);
}

void insere(struct Livro *p)
{
    struct Livro *novo = (struct Livro *)malloc(sizeof(struct Livro));
    printf("Titulo: ");
    lerString(novo->titulo, sizeof(novo->titulo));
    printf("Autor: ");
    lerString(novo->autor, sizeof(novo->autor));
    printf("Codigo: ");
    lerString(novo->codigo, sizeof(novo->codigo));
    printf("Ano de publicacao: ");
    scanf("%d", &novo->ano);
    getchar();

    novo->proximo = p->proximo;
    p->proximo = novo;

    printf("Livro adicionado com sucesso!\n");
}

void listar(struct Livro *p)
{
    struct Livro *atual = p->proximo;
    if (atual == NULL)
    {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    while (atual != NULL)
    {
        printf("\nTitulo: %s\n", atual->titulo);
        printf("Autor: %s\n", atual->autor);
        printf("Codigo: %s\n", atual->codigo);
        printf("Ano de publicacao: %d\n", atual->ano);

        atual = atual->proximo;
    }
}

Livro *buscar(struct Livro *p, char *titulo)
{
    Livro *atual = p->proximo;

    while (atual != NULL)
    {
        if (strcasecmp(atual->titulo, titulo) == 0)
        {
            return atual;
        }
        atual = atual->proximo;
    }

    return NULL;
}

void editar(struct Livro *p)
{
    char busca[80];
    int op;

    printf("Digite o titulo do livro a ser editado: ");
    lerString(busca, sizeof(busca));

    Livro *edit = buscar(p, busca);

    if (edit == NULL)
    {
        printf("Titulo nao encontrado.\n");
        return;
    }

    printf("\nO que deseja alterar?\n");
    printf("1 - Titulo\n");
    printf("2 - Autor\n");
    printf("3 - Codigo\n");
    printf("4 - Ano\n");
    printf("Escolha: ");
    scanf("%d", &op);
    getchar();

    switch (op)
    {
    case 1:
        printf("Novo titulo: ");
        lerString(edit->titulo, sizeof(edit->titulo));
        break;
    case 2:
        printf("Novo autor: ");
        lerString(edit->autor, sizeof(edit->autor));
        break;
    case 3:
        printf("Novo codigo: ");
        lerString(edit->codigo, sizeof(edit->codigo));
        break;
    case 4:
        printf("Novo ano: ");
        scanf("%d", &edit->ano);
        getchar();
        break;
    default:
        printf("Opcao invalida.\n");
        return;
    }

    printf("Alteracao Concluida.\n");
}

void excluir(struct Livro *p)
{
    char titulo[80];
    printf("Digite o titulo do livro a ser excluido: ");
    lerString(titulo, sizeof(titulo));

    Livro *anterior = p;
    Livro *atual = p->proximo;

    while (atual != NULL)
    {
        if (strcasecmp(atual->titulo, titulo) == 0)
        {
            anterior->proximo = atual->proximo;
            free(atual);
            printf("Livro excluido com sucesso!\n");
            return;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    printf("Livro nao encontrado.\n");
}

void exportar(struct Livro *p)
{
    FILE *f = fopen("catalogo exportado.txt", "w");
    if (!f)
    {
        printf("Erro ao criar arquivo de exportacao.\n");
        return;
    }
    for (Livro *atual = p->proximo; atual != NULL; atual = atual->proximo)
    {
        fprintf(f, "%s|%s|%s|%d\n", atual->titulo, atual->autor, atual->codigo, atual->ano);
    }
    printf("Catalogo exportado com sucesso!\n");
    fclose(f);
}

void carregar(struct Livro *p)
{
    FILE *f = fopen("catalogo_inicial.txt", "r");
    struct Livro *novo, *last = p;
    if (!f)
    {
        printf("Arquivo de catalogo nao encontrado. Iniciando com catalogo vazio.\n");
        return;
    }
    while (1)
    {
        novo = (struct Livro *)malloc(sizeof(struct Livro));
        if (fscanf(f, "%79[^|]|%49[^|]|%19[^|]|%d\n", novo->titulo, novo->autor, novo->codigo, &novo->ano) != 4)
        {
            free(novo);
            break;
        }
        novo->proximo = NULL;
        last->proximo = novo;
        last = novo;
    }
    fclose(f);
}

void liberar(struct Livro *p)
{
    Livro *atual = p;
    Livro *prox;

    while (atual != NULL)
    {
        prox = atual->proximo;
        free(atual);
        atual = prox;
    }
}

void menuBuscar(struct Livro *p)
{
    char titulo[80];

    printf("Digite o titulo do livro: ");
    lerString(titulo, sizeof(titulo));

    Livro *encontrado = buscar(p, titulo);

    if (encontrado == NULL)
    {
        printf("Titulo nao encontrado.\n");
        return;
    }

    printf("\nLivro encontrado:\n");
    printf("Titulo: %s\n", encontrado->titulo);
    printf("Autor: %s\n", encontrado->autor);
    printf("Codigo: %s\n", encontrado->codigo);
    printf("Ano: %d\n", encontrado->ano);
}