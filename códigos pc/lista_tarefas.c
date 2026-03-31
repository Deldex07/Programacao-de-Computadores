#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct tarefa
{
    char descricao[100];
    int prioridade;
    int tempo;
    struct tarefa *prox;
} Tarefa;

Tarefa *criar_lista(void);
void carregar_arquivo(Tarefa *lista);
void inserir_tarefa(Tarefa *lista, char *descricao, int prioridade, int tempo);
void listar_tarefas(Tarefa *lista);
void remover_tarefa(Tarefa *lista, char *descricao);
void salvar_arquivo(Tarefa *lista);
void liberar_lista(Tarefa *lista);

int main(void)
{
    Tarefa *lista = criar_lista();
    int op;
    char desc[100];
    int prioridade, tempo;

    carregar_arquivo(lista);

    do
    {
        printf("\n1 - Inserir tarefa");
        printf("\n2 - Listar tarefas");
        printf("\n3 - Remover tarefa");
        printf("\n4 - Sair");
        printf("\nOpcao: ");
        scanf("%d", &op);
        getchar();

        switch (op)
        {
        case 1:
            printf("Descricao: ");
            fgets(desc, 100, stdin);
            desc[strcspn(desc, "\n")] = '\0';

            printf("Prioridade: ");
            scanf("%d", &prioridade);
            printf("Tempo (min): ");
            scanf("%d", &tempo);
            getchar();

            inserir_tarefa(lista, desc, prioridade, tempo);
            break;

        case 2:
            listar_tarefas(lista);
            break;

        case 3:
            printf("Descricao da tarefa a remover: ");
            fgets(desc, 100, stdin);
            desc[strcspn(desc, "\n")] = '\0';

            remover_tarefa(lista, desc);
            break;

        case 4:
            salvar_arquivo(lista);
            liberar_lista(lista);
            break;
        }
    } while (op != 4);

    return 0;
}

Tarefa *criar_lista(void)
{
    struct tarefa *head = (struct tarefa *)malloc(sizeof(struct tarefa));
    head->prox = NULL;
    return head;
}
void carregar_arquivo(Tarefa *lista)
{
    FILE *f = fopen("tarefas.txt", "r");
    if (!f)
    {
        return;
    }

    char desc[100];
    int prioridade, tempo;

    while (fscanf(f, "%99[^|]|%d|%d\n", desc, &prioridade, &tempo) == 3)
    {
        inserir_tarefa(lista, desc, prioridade, tempo);
    }

    fclose(f);
}

void inserir_tarefa(Tarefa *lista, char *descricao, int prioridade, int tempo)
{
    Tarefa *novo = (Tarefa *)malloc(sizeof(Tarefa));
    if (!novo)
    {
        printf("Erro ao alocar memoria\n");
        exit(1);
    }

    strcpy(novo->descricao, descricao);
    novo->prioridade = prioridade;
    novo->tempo = tempo;
    novo->prox = NULL;

    Tarefa *ant = lista;
    Tarefa *atual = lista->prox;

    while (atual != NULL &&
           (atual->prioridade < prioridade ||
            (atual->prioridade == prioridade && atual->tempo < tempo)))
    {
        ant = atual;
        atual = atual->prox;
    }

    novo->prox = atual;
    ant->prox = novo;
}

void listar_tarefas(Tarefa *lista)
{
    Tarefa *atual = lista->prox;
    if (atual == NULL)
    {
        printf("Nenhuma tarefa encontrada.\n");
        return;
    }
    while (atual != NULL)
    {
        printf("Descricao: %s\n", atual->descricao);
        printf("Prioridade: %d\n", atual->prioridade);
        printf("Tempo: %d\n", atual->tempo);
        printf("\n");
        atual = atual->prox;
    }
}
void remover_tarefa(Tarefa *lista, char *descricao)
{
    printf("Removendo tarefa: %s\n", descricao);
    Tarefa *atual = lista;
    Tarefa *prox;
    while (atual->prox != NULL)
    {
        if (strcmp(atual->prox->descricao, descricao) == 0)
        {
            prox = atual->prox;
            atual->prox = prox->prox;
            free(prox);
            return;
        }
        atual = atual->prox;
    }
}
void salvar_arquivo(Tarefa *lista)
{
    FILE *f = fopen("tarefas.txt", "w");
    if (!f)
    {
        printf("Erro ao abrir arquivo\n");
        return;
    }
    struct tarefa *atual = lista->prox;
    while (atual != NULL)
    {
        fprintf(f, "%s|%d|%d\n", atual->descricao, atual->prioridade, atual->tempo);
        atual = atual->prox;
    }
    fclose(f);
}
void liberar_lista(Tarefa *lista)
{
    Tarefa *atual = lista;
    Tarefa *prox;
    while (atual != NULL)
    {
        prox = atual->prox;
        free(atual);
        atual = prox;
    }
}