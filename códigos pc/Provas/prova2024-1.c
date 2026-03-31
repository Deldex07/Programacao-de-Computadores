#include <stdio.h>
#include <stdlib.h>

typedef struct pares
{
    int custo;
    int prioridade;
    struct pares *prox;
} pares;

struct pares *cria(void);
void inserir(struct pares *p, int custo, int prioridade);
void salvar(struct pares *p);
void carrega(struct pares *p);

int main()
{
    struct pares *l;
    l = cria();
    carrega(l);
    salvar(l);
    return 0;
}

struct pares *cria(void)
{
    struct pares *head = malloc(sizeof(struct pares));
    if (head == NULL)
    {
        printf("Erro ao alocar memória\n");
        exit(1);
    }
    head->prox = NULL;
    return head;
}

void inserir(struct pares *p, int custo, int prioridade)
{
    struct pares *novo = malloc(sizeof(struct pares));
    if (novo == NULL)
    {
        printf("Erro ao alocar memória\n");
        exit(1);
    }

    novo->custo = custo;
    novo->prioridade = prioridade;
    novo->prox = NULL;

    struct pares *ant = p;
    struct pares *atual = p->prox;

    /* ordenação por prioridade (desc) e custo (desc) */
    while (atual != NULL &&
           (atual->prioridade > prioridade ||
            (atual->prioridade == prioridade && atual->custo > custo)))
    {
        ant = atual;
        atual = atual->prox;
    }

    novo->prox = atual;
    ant->prox = novo;
}

void salvar(struct pares *p)
{
    FILE *f = fopen("saida.txt", "w");
    if (!f)
    {
        printf("Erro ao abrir o arquivo\n");
        exit(1);
    }

    struct pares *current = p->prox;
    while (current != NULL)
    {
        fprintf(f, "%d %d\n", current->prioridade, current->custo);
        current = current->prox;
    }

    fclose(f);
    printf("Exportado com sucesso.\n");
}

void carrega(struct pares *p)
{
    FILE *f = fopen("entrada.txt", "r");
    int prioridade, custo;

    if (!f)
    {
        printf("Erro ao abrir o arquivo\n");
        exit(1);
    }

    while (fscanf(f, "%d %d", &prioridade, &custo) == 2)
    {
        inserir(p, custo, prioridade);
    }

    fclose(f);
    printf("Importado com sucesso.\n");
}
