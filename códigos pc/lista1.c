#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct No
{
    char nome[50];
    int idade;
    struct No *prox;
};
struct No *cria_lista(void);
void carregar_arquivo(struct No *l);
void imprimir_lista(struct No *lista);
void salvar_arquivo(struct No *lista);

int main()
{
    struct No *l;
    l = cria_lista();
    carregar_arquivo(l);
    imprimir_lista(l);
    salvar_arquivo(l);
}

struct No *cria_lista(void)
{
    struct No *head = malloc(sizeof(struct No));
    head->prox = NULL;
    return head;
}

void carregar_arquivo(struct No *l)
{
    FILE *f = fopen("dados.txt", "r");
    if (!f)
    {
        printf("Erro ao abrir o arquivo dados.txt\n");
        return;
    }
    while (1)
    {
        struct No *load = (struct No *)malloc(sizeof(struct No));
        if (!load)
        {
            printf("Erro ao alocar memoria\n");
            fclose(f);
            return;
        }
        if (fscanf(f, "%49s %d\n", load->nome, &load->idade) != 2)
        {
            free(load);
            break;
        }

        struct No *atual = l;
        while (atual->prox != NULL)
        {
            atual = atual->prox;
        }
        atual->prox = load;
        load->prox = NULL;
    }
    fclose(f);
}
void imprimir_lista(struct No *lista)
{
    struct No *atual = lista->prox;
    while (atual != NULL)
    {
        printf("%s, %d\n", atual->nome, atual->idade);
        atual = atual->prox;
    }
}
void salvar_arquivo(struct No *lista)
{
    FILE *f = fopen("dados.txt", "w");
    if (!f)
    {
        printf("Erro ao abrir o arquivo dados.txt para escrita\n");
        return;
    }
    struct No *atual = lista->prox;
    while (atual != NULL)
    {
        fprintf(f, "%s %d\n", atual->nome, atual->idade);
        atual = atual->prox;
    }
    fclose(f);
    printf("Catalogo salvo com sucesso!\n");
}