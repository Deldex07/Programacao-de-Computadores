#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int x, y;
    struct No *prox;
} No;

void read(const char *file_name, No *Q1, No *Q2, No *Q3, No *Q4);
void show(const char *file_name, No *Q1);
void insert(No *list, int x, int y);

int main()
{
    No *Q1 = malloc(sizeof(No));
    No *Q2 = malloc(sizeof(No));
    No *Q3 = malloc(sizeof(No));
    No *Q4 = malloc(sizeof(No));

    if (Q1 == NULL || Q2 == NULL || Q3 == NULL || Q4 == NULL)
    {
        printf("Erro ao alocar memoria\n");
        return 1;
    }

    Q1->prox = NULL;
    Q2->prox = NULL;
    Q3->prox = NULL;
    Q4->prox = NULL;

    read("input.txt", Q1, Q2, Q3, Q4);
    show("output.txt", Q1);

    return 0;
}

void read(const char *file_name, No *Q1, No *Q2, No *Q3, No *Q4)
{
    FILE *f = fopen(file_name, "r");
    if (f == NULL)
    {
        printf("Erro ao abrir o arquivo %s\n", file_name);
        return;
    }

    int x, y;
    while (fscanf(f, "%d %d", &x, &y) == 2)
    {
        if (x > 0 && y > 0)
        {
            insert(Q1, x, y);
        }
        else if (x < 0 && y > 0)
        {
            insert(Q2, x, y);
        }
        else if (x < 0 && y < 0)
        {
            insert(Q3, x, y);
        }
        else if (x > 0 && y < 0)
        {
            insert(Q4, x, y);
        }
    }

    fclose(f);
}

void show(const char *file_name, No *Q1)
{
    FILE *f = fopen(file_name, "w");
    if (f == NULL)
    {
        printf("Erro ao abrir o arquivo %s\n", file_name);
        exit(1);
    }

    No *aux = Q1->prox;
    while (aux != NULL)
    {
        fprintf(f, "%d %d\n", aux->x, aux->y);
        aux = aux->prox;
    }

    fclose(f);
}

void insert(No *list, int x, int y)
{
    No *new = malloc(sizeof(No));
    if (new == NULL)
    {
        printf("Erro ao alocar memória\n");
        exit(1);
    }

    new->x = x;
    new->y = y;
    new->prox = NULL;

    No *aux = list;
    while (aux->prox != NULL)
    {
        aux = aux->prox;
    }
    aux->prox = new;
}
