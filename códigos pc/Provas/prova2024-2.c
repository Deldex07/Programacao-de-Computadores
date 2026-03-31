#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct pragas
{
    char nome_popular[200];
    char nome_cientifico[200];
    char culturas[200];
    int quantidade;
    int temperatura_min;
    int temperatura_max;
    char condicoes[200];
    struct pragas *prox;
};

struct pragas *cria(void);
void imprime(struct pragas *lista);
void carrega(struct pragas *lista);

int main()
{
    struct pragas *lista;
    lista = cria();
    carrega(lista);
    imprime(lista);
    return 0;
}

struct pragas *cria(void)
{
    struct pragas *head = (struct pragas *)malloc(sizeof(struct pragas));
    head->prox = NULL;
    return head;
}
void imprime(struct pragas *lista)
{
    lista = lista->prox;
    if (lista == NULL)
    {
        printf("Lista vazia\n");
        return;
    }
    while (lista != NULL)
    {
        printf("Nome popular: %s\n", lista->nome_popular);
        printf("Nome cientifico: %s\n", lista->nome_cientifico);
        printf("Culturas: %s\n", lista->culturas);
        printf("Quantidade: %d\n", lista->quantidade);
        printf("Temperatura minima: %d\n", lista->temperatura_min);
        printf("Temperatura maxima: %d\n", lista->temperatura_max);
        printf("Condicoes: %s\n", lista->condicoes);
        printf("------------------------------\n");
        lista = lista->prox;
    }
}
void carrega(struct pragas *lista)
{
    FILE *f = fopen("dados.txt", "r");
    if (!f)
    {
        printf("Erro ao abrir o arquivo\n");
        return;
    }

    while (1)
    {
        struct pragas *load = malloc(sizeof(struct pragas));

        if (load == NULL)
        {
            printf("Erro ao alocar memoria\n");
            fclose(f);
            return;
        }

        if (fscanf(f,
                   " %199[^|]|%199[^|]|%199[^|]|%d|%d|%d|%199[^\n]",
                   load->nome_popular,
                   load->nome_cientifico,
                   load->culturas,
                   &load->quantidade,
                   &load->temperatura_min,
                   &load->temperatura_max,
                   load->condicoes) != 7)
        {
            free(load);
            break;
        }
        load->prox = NULL;
        struct pragas *ant = lista;
        struct pragas *atual = lista->prox;

        while (atual != NULL &&
               strcmp(load->nome_popular, atual->nome_popular) > 0)
        {
            ant = atual;
            atual = atual->prox;
        }

        ant->prox = load;
        load->prox = atual;
    }

    fclose(f);
}