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

struct Registro
{
    char campo[100];
    int x;
    int y;
};

struct No *cria_lista(void);
void carregar(struct No *l);
void salvar(struct No *l);
void imprime(struct No *l);

int main()
{
    struct No *l;
    l = cria_lista();
    carregar(l);
    imprime(l);
    salvar(l);

    return 0;
}

struct No *cria_lista(void)
{
    struct No *head = (struct No *)malloc(sizeof(struct No));
    if (head == NULL)
    {
        printf("Erro ao alocar memoria\n");
        exit(1);
    }
    head->prox = NULL;
    return head;
}
void carregar(struct No *l)
{
    FILE *f = fopen("dados.bin", "rb");
    if (!f)
    {
        printf("Erro ao abrir o arquivo dados.bin\n");
        exit(1);
    }
    struct Registro r;
    while (fread(&r, sizeof(struct Registro), 1, f) == 1)
    {
        struct No *novo = malloc(sizeof(struct No));
        if (!novo)
        {
            printf("Erro ao alocar memoria\n");
            fclose(f);
            exit(1);
        }
        strcpy(novo->campo, r.campo);
        novo->x = r.x;
        novo->y = r.y;
        novo->prox = NULL;

        struct No *ant = l, *atual = l->prox;
        while (atual && strcmp(novo->campo, atual->campo) > 0)
        {
            ant = atual;
            atual = atual->prox;
        }
        novo->prox = atual;
        ant->prox = novo;
    }
    fclose(f);
}
void salvar(struct No *l)
{
    FILE *f = fopen("dados.bin", "wb");
    if (!f)
    {
        printf("Erro ao abrir o arquivo dados.bin para escrita\n");
        exit(1);
    }
    struct No *p = l->prox;
    struct Registro r;
    while (p)
    {
        strcpy(r.campo, p->campo);
        r.x = p->x;
        r.y = p->y;
        fwrite(&r, sizeof(struct Registro), 1, f);
        p = p->prox;
    }

    fclose(f);
    printf("Arquivo binário salvo.\n");
}
void imprime(struct No *l)
{
    struct No *p = l->prox;
    if (!p)
    {
        printf("Lista vazia\n");
        return;
    }
    while (p)
    {
        printf("%s %d %d\n", p->campo, p->x, p->y);
        p = p->prox;
    }
}