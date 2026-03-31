#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct lfrutas
{
    char nome[100];
    char tipo[100];
    int horas_frio_min;
    int horas_frio_max;
    struct lfrutas *prox;
};

struct lfrutas *cria(void);
void carrega(struct lfrutas *lista);
void salva(struct lfrutas *lista);

int main()
{
    struct lfrutas *l;

    l = cria();
    carrega(l);
    salva(l);

    return 0;
}

struct lfrutas *cria(void)
{
    struct lfrutas *head = malloc(sizeof(struct lfrutas));
    if (!head)
    {
        printf("Erro ao alocar memoria\n");
        exit(1);
    }
    head->prox = NULL;
    return head;
}

void carrega(struct lfrutas *lista)
{
    FILE *f = fopen("entrada.txt", "r");
    if (!f)
    {
        printf("Erro ao abrir o arquivo entrada.txt\n");
        return;
    }

    while (1)
    {
        struct lfrutas *novo = malloc(sizeof(struct lfrutas));
        if (!novo)
        {
            printf("Erro ao alocar memoria\n");
            fclose(f);
            return;
        }

        if (fscanf(f, " %99[^;];%99[^;];%d;%d",
                   novo->nome,
                   novo->tipo,
                   &novo->horas_frio_min,
                   &novo->horas_frio_max) != 4)
        {
            free(novo);
            break;
        }

        struct lfrutas *ant = lista;
        struct lfrutas *atual = lista->prox;

        while (atual != NULL && strcmp(novo->nome, atual->nome) > 0)
        {
            ant = atual;
            atual = atual->prox;
        }

        novo->prox = atual;
        ant->prox = novo;
    }

    fclose(f);
}

void salva(struct lfrutas *lista)
{
    FILE *f = fopen("saida.txt", "w");
    if (!f)
    {
        printf("Erro ao salvar arquivo\n");
        return;
    }

    struct lfrutas *p = lista->prox;
    while (p != NULL)
    {
        fprintf(f, "%s;%s;%d;%d\n",
                p->nome,
                p->tipo,
                p->horas_frio_min,
                p->horas_frio_max);
        p = p->prox;
    }

    fclose(f);
    printf("Catalogo salvo com sucesso.\n");
}