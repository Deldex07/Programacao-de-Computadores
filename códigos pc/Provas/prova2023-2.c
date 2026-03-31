#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct No
{
    char letra;
    struct No *prox;
} No;

void read(const char *file_name, No **Vogais, No **Consoantes);
void show(const char *file_name, No **Vogais, No **Consoantes);
void insert(No **lista, char letra);
int vogal(char letra);
int consoante(char letra);

int main()
{
    No *Vogais = malloc(sizeof(No));
    No *Consoantes = malloc(sizeof(No));

    if (Vogais == NULL || Consoantes == NULL)
    {
        printf("Erro ao alocar memoria\n");
        return 1;
    }

    Vogais->prox = NULL;
    Consoantes->prox = NULL;

    read("entrada.txt", &Vogais, &Consoantes);
    show("saida.txt", &Vogais, &Consoantes);

    /* libera lista de vogais */
    No *aux = Vogais->prox;
    while (aux != NULL)
    {
        No *temp = aux;
        aux = aux->prox;
        free(temp);
    }
    free(Vogais);

    /* libera lista de consoantes */
    aux = Consoantes->prox;
    while (aux != NULL)
    {
        No *temp = aux;
        aux = aux->prox;
        free(temp);
    }
    free(Consoantes);

    return 0;
}

int vogal(char letra)
{
    letra = toupper((unsigned char)letra);
    return (letra == 'A' || letra == 'E' || letra == 'I' ||
            letra == 'O' || letra == 'U');
}

int consoante(char letra)
{
    letra = toupper((unsigned char)letra);
    return isalpha((unsigned char)letra) && !vogal(letra);
}

void read(const char *file_name, No **Vogais, No **Consoantes)
{
    FILE *f = fopen(file_name, "r");
    if (f == NULL)
    {
        printf("Erro ao abrir arquivo %s\n", file_name);
        return;
    }

    char letra;
    while (fscanf(f, " %c", &letra) == 1)
    {
        if (vogal(letra))
        {
            insert(Vogais, letra);
        }
        else if (consoante(letra))
        {
            insert(Consoantes, letra);
        }
    }

    fclose(f);
}

void show(const char *file_name, No **Vogais, No **Consoantes)
{
    FILE *f = fopen(file_name, "w");
    if (f == NULL)
    {
        printf("Erro ao abrir arquivo %s\n", file_name);
        exit(1);
    }

    fprintf(f, "Vogais:\n");
    No *aux = (*Vogais)->prox;
    while (aux != NULL)
    {
        fprintf(f, "%c\n", aux->letra);
        aux = aux->prox;
    }

    fprintf(f, "Consoantes:\n");
    aux = (*Consoantes)->prox;
    while (aux != NULL)
    {
        fprintf(f, "%c\n", aux->letra);
        aux = aux->prox;
    }

    fclose(f);
}

void insert(No **lista, char letra)
{
    No *novo = malloc(sizeof(No));
    if (novo == NULL)
    {
        printf("Erro ao alocar memoria\n");
        exit(1);
    }

    novo->letra = letra;
    novo->prox = NULL;

    No *ant = *lista;
    No *atual = (*lista)->prox;

    /* inserção ordenada */
    while (atual != NULL && atual->letra < letra)
    {
        ant = atual;
        atual = atual->prox;
    }

    novo->prox = atual;
    ant->prox = novo;
}
