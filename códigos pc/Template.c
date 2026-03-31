#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct No
{
    char campo[100];
    int x;
    int y;
    struct No *prox;
};

struct No *cria_lista(void);
void carregar(struct No *lista);
void salva(struct No *lista);
void imprime(struct No *lista);
void libera_lista(struct No *lista);

int main()
{
    struct No *l;
    l = cria_lista();
    carregar(l);
    imprime(l);
    salva(l);
    libera_lista(l);

    return 0;
}

struct No *cria_lista(void)
{
    struct No *lista = (struct No *)malloc(sizeof(struct No));
    if (lista == NULL)
    {
        printf("Erro ao alocar memoria\n");
        exit(1);
    }
    lista->prox = NULL;
    return lista;
}

void carregar(struct No *lista)
{
    FILE *f = fopen("dados.txt", "r");
    if (!f)
    {
        printf("Erro ao abrir dados.txt ou arquivo inexistente\n");
        return;
    }

    while (1)
    {
        struct No *novo = (struct No *)malloc(sizeof(struct No));
        if (!novo)
        {
            printf("Erro ao alocar memoria\n");
            fclose(f);
            return;
        }

        if (fscanf(f, " %99[^\n]\n%d\n%d",
                   novo->campo,
                   &novo->x,
                   &novo->y) != 3)
        {
            free(novo);
            break;
        }
        novo->prox = NULL;

        struct No *ant = lista;
        struct No *atual = lista->prox;

        while (atual != NULL && strcmp(novo->campo, atual->campo) > 0)
        {
            ant = atual;
            atual = atual->prox;
        }

        novo->prox = atual;
        ant->prox = novo;
    }

    fclose(f);
}

void salva(struct No *lista)
{
    FILE *f = fopen("dados.txt", "w");
    if (!f)
    {
        printf("Erro ao salvar arquivo\n");
        return;
    }

    struct No *p = lista->prox;
    while (p != NULL)
    {
        fprintf(f, "%s\n%d\n%d\n",
                p->campo,
                p->x,
                p->y);
        p = p->prox;
    }

    fclose(f);
    printf("Catalogo salvo.\n");
}

void imprime(struct No *lista)
{
    struct No *p = lista->prox;
    if (p == NULL)
    {
        printf("Lista vazia.\n");
        return;
    }

    while (p != NULL)
    {
        printf("%s\n%d\n%d\n",
               p->campo,
               p->x,
               p->y);
        p = p->prox;
    }
}

void libera_lista(struct No *lista)
{
    struct No *atual = lista;
    while (atual != NULL)
    {
        struct No *tmp = atual;
        atual = atual->prox;
        free(tmp);
    }
}