#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define stricmp _stricmp
#else
#include <string.h>
#endif

typedef struct Personagem
{
    char nome[50];
    char classe[20];
    char poder[100];
    char era[20];
    char alinhamento[20];
    struct Personagem *prox;
} Personagem;

/* --- Utilidades --- */
int menu(void);
int lerString(char *str, int tamanho);
struct Personagem *cria(void);

/* --- CRUD --- */
void adicionar(struct Personagem *p);
void listar(struct Personagem *p);
struct Personagem *buscar(struct Personagem *p, const char *nome);
void editar(struct Personagem *p);
// void excluir(struct Personagem *p);
int existenome(struct Personagem *p, const char *nome);

/* --- Filtros --- */
void filtrarClasse(struct Personagem *p);
void filtrarEra(struct Personagem *p);
void filtrarAlinhamento(struct Personagem *p);

/* --- Submenus --- */
void menuListar(struct Personagem *p);
void menuFiltrar(struct Personagem *p);
void menuBuscar(struct Personagem *p);

/* --- Arquivos --- */
void salvar(struct Personagem *p);
void carregar(struct Personagem *p);

int main()
{
    struct Personagem *cat;
    int opcao, posicao;
    cat = cria();
    carregar(cat);
    char nome[50];

    for (;;)
    {
        opcao = menu();

        switch (opcao)
        {
        case 1:
            adicionar(cat);
            break;
        case 2:
            menuListar(cat);
            break;
        case 3:
            menuBuscar(cat);
            break;

        case 4:
            menuFiltrar(cat);
            break;
        // case 5:
        //     excluir(catalogo, &qtd);
        //     break;
        case 6:
            editar(cat);
            break;
        case 0:
            salvar(cat);
            printf("Saindo...\n");
            break;
        default:
            printf("Opcao invalida!\n");
        }
    };

    return 0;
}

struct Personagem *cria(void)
{
    struct Personagem *novo = (struct Personagem *)malloc(sizeof(struct Personagem));
    novo->prox = NULL;
    return novo;
}

int menu(void)
{
    int c;

    printf("\n========== CATALOGO DE PERSONAGENS ==========\n");
    printf("1 - Adicionar personagem\n");
    printf("2 - Listar personagens\n");
    printf("3 - Buscar por nome\n");
    printf("4 - Filtrar\n");
    printf("5 - Excluir personagem\n");
    printf("6 - Editar personagem\n");
    printf("0 - Sair\n");
    printf("Escolha: ");

    if (scanf("%d", &c) != 1)
    {
        while (getchar() != '\n')
            ;
        return -1;
    }

    getchar(); // limpa \n
    return c;
}

void menuListar(struct Personagem *p)
{
    printf("\n--- Lista de Personagens ---\n");
    listar(p);
}

void menuFiltrar(struct Personagem *p)
{
    int opcao;

    printf("\n--- Menu de Filtro ---\n");
    printf("1 - Filtrar por classe\n");
    printf("2 - Filtrar por era\n");
    printf("3 - Filtrar por alinhamento\n");
    printf("0 - Voltar\n");
    printf("Escolha: ");

    if (scanf("%d", &opcao) != 1)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
        return;
    }
    getchar();

    switch (opcao)
    {
    case 1:
        filtrarClasse(p);
        break;
    case 2:
        filtrarEra(p);
        break;
    case 3:
        filtrarAlinhamento(p);
        break;
    case 0:
        return;
    default:
        printf("Opcao invalida!\n");
        break;
    }
}

void menuBuscar(struct Personagem *p)
{
    char nome[50];
    struct Personagem *res;

    printf("Nome para buscar: ");
    lerString(nome, sizeof(nome));

    res = buscar(p, nome);

    if (res == NULL)
    {
        printf("Nenhum personagem com esse nome foi encontrado.\n");
        return;
    }

    printf("\nPersonagem encontrado!\n");
    printf("Nome: %s\n", res->nome);
    printf("Classe: %s\n", res->classe);
    printf("Poder: %s\n", res->poder);
    printf("Era: %s\n", res->era);
    printf("Alinhamento: %s\n", res->alinhamento);
}

int lerString(char *str, int tamanho)
{
    char c;
    int i;

    for (i = 0; i < tamanho - 1; i++)
    {
        c = getchar();
        if (c == '\n' || c == EOF)
        {
            break;
        }
        str[i] = c;
    }

    str[i] = '\0';

    if (c != '\n')
    {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

void adicionar(struct Personagem *p)
{
    struct Personagem *nova;
    nova = (struct Personagem *)malloc(sizeof(struct Personagem));

    printf("\nNome: ");
    lerString(nova->nome, sizeof(nova->nome));

    if (existenome(p, nova->nome))
    {
        printf("Nome ja existe!\n");
        free(nova);
        return;
    }

    printf("Classe: ");
    lerString(nova->classe, sizeof(nova->classe));

    printf("Poder: ");
    lerString(nova->poder, sizeof(nova->poder));

    printf("Era: ");
    lerString(nova->era, sizeof(nova->era));

    printf("Alinhamento: ");
    lerString(nova->alinhamento, sizeof(nova->alinhamento));

    nova->prox = p->prox;
    p->prox = nova;

    printf("Personagem adicionado!\n");
}

void listar(struct Personagem *p)
{
    struct Personagem *atual = p->prox;

    if (atual == NULL)
    {
        printf("Nenhum personagem cadastrado.\n");
        return;
    }

    while (atual != NULL)
    {
        printf("\nNome: %s\n", atual->nome);
        printf("Classe: %s\n", atual->classe);
        printf("Poder: %s\n", atual->poder);
        printf("Era: %s\n", atual->era);
        printf("Alinhamento: %s\n", atual->alinhamento);

        atual = atual->prox;
    }
}

struct Personagem *buscar(struct Personagem *p, const char *nome)
{
    struct Personagem *atual = p->prox;

    while (atual != NULL)
    {
        if (stricmp(atual->nome, nome) == 0)
            return atual;

        atual = atual->prox;
    }
    return NULL;
}

// void excluir(Personagem vet[], int *qtd)
// {
//     char nomeBusca[50];
//     printf("Nome para excluir: ");
//     lerString(nomeBusca, sizeof(nomeBusca));

//     for (int i = 0; i < *qtd; i++)
//     {
//         if (stricmp(vet[i].nome, nomeBusca) == 0)
//         {
//             for (int j = i; j < *qtd - 1; j++)
//                 vet[j] = vet[j + 1];

//             (*qtd)--;
//             printf("Excluido com sucesso.\n");
//             return;
//         }
//     }
//     printf("Nao encontrado.\n");
// }

int existenome(struct Personagem *p, const char *nome)
{
    struct Personagem *atual = p->prox;
    while (atual != NULL)
    {
        if (stricmp(atual->nome, nome) == 0)
            return 1;
        atual = atual->prox;
    }
    return 0;
}

/* ---------------- FILTROS ---------------- */

void filtrarClasse(struct Personagem *p)
{
    struct Personagem *atual = p->prox;
    char classe[20];
    int find = 0;

    printf("Classe: ");
    lerString(classe, sizeof(classe));

    while (atual != NULL)
    {
        if (stricmp(atual->classe, classe) == 0)
        {
            printf("%s\n", atual->nome);
            find = 1;
        }
        atual = atual->prox;
    }
    if (!find)
        printf("Nenhum personagem encontrado.\n");
}

void filtrarEra(struct Personagem *p)
{
    struct Personagem *atual = p->prox;
    char era[20];
    int find = 0;

    printf("Era: ");
    lerString(era, sizeof(era));

    while (atual != NULL)
    {
        if (stricmp(atual->era, era) == 0)
        {
            printf("%s\n", atual->nome);
            find = 1;
        }
        atual = atual->prox;
    }
    if (!find)
        printf("Nenhum personagem encontrado.\n");
}

void filtrarAlinhamento(struct Personagem *p)
{
    struct Personagem *atual = p->prox;
    char al[20];
    int found = 0;

    printf("Alinhamento: ");
    lerString(al, sizeof(al));

    while (atual != NULL)
    {
        if (stricmp(atual->alinhamento, al) == 0)
        {
            printf("%s\n", atual->nome);
            found = 1;
        }
        atual = atual->prox;
    }
    if (!found)
        printf("Nenhum personagem encontrado.\n");
}

/* ---------------- ARQUIVOS ---------------- */

void salvar(struct Personagem *p)
{
    FILE *f = fopen("catalogo.txt", "w");
    if (!f)
        return;

    for (struct Personagem *atual = p->prox; atual != NULL; atual = atual->prox)
    {
        fprintf(f, "%s;%s;%s;%s;%s\n", atual->nome, atual->classe, atual->poder, atual->era, atual->alinhamento);
    }

    fclose(f);
}

void carregar(struct Personagem *p)
{
    FILE *f = fopen("catalogo.txt", "r");
    struct Personagem *novo, *last = p;
    if (!f)
        return;

    while (1)
    {
        novo = (struct Personagem *)malloc(sizeof(struct Personagem));
        if (fscanf(f, "%49[^;];%19[^;];%99[^;];%19[^;];%19[^\n]\n", novo->nome, novo->classe, novo->poder, novo->era, novo->alinhamento) != 5)
        {
            free(novo);
            break;
        }
        novo->prox = NULL;
        last->prox = novo;
        last = novo;
    }

    fclose(f);
}

void editar(struct Personagem *p)
{
    char busca[50];
    struct Personagem *edit = p->prox;
    printf("\nNome do personagem para Editar: ");
    lerString(busca, sizeof(busca));

    edit = buscar(p, busca);

    if (edit == NULL)
    {
        printf("Personagem nao encontrado.\n");
        return;
    }

    while (edit != NULL)
    {
        if (stricmp(edit->nome, busca) == 0)
        {
            char tmp[200];

            printf("-- Edicao --\n");

            printf("Novo nome (Enter para manter): ");
            lerString(tmp, sizeof(tmp));

            if (strlen(tmp) > 0)
            {
                // Verificar duplicado
                if (existenome(p, tmp) != 0)
                {
                    printf("Erro: Já existe outro personagem com esse nome!\n");
                    return;
                }
                strncpy(edit->nome, tmp, sizeof(edit->nome) - 1);
                edit->nome[sizeof(edit->nome) - 1] = '\0';
            }

            printf("Nova classe (Enter para manter): ");
            lerString(tmp, sizeof(tmp));
            if (strlen(tmp) > 0)
            {
                strncpy(edit->classe, tmp, sizeof(edit->classe) - 1);
                edit->classe[sizeof(edit->classe) - 1] = '\0';
            }
            printf("Novo poder (Enter para manter): ");
            lerString(tmp, sizeof(tmp));
            if (strlen(tmp) > 0)
            {
                strncpy(edit->poder, tmp, sizeof(edit->poder) - 1);
                edit->poder[sizeof(edit->poder) - 1] = '\0';
            }
            printf("Nova era (Enter para manter): ");
            lerString(tmp, sizeof(tmp));
            if (strlen(tmp) > 0)
            {
                strncpy(edit->era, tmp, sizeof(edit->era) - 1);
                edit->era[sizeof(edit->era) - 1] = '\0';
            }
            printf("Novo alinhamento (Enter para manter): ");
            lerString(tmp, sizeof(tmp));
            if (strlen(tmp) > 0)
            {
                strncpy(edit->alinhamento, tmp, sizeof(edit->alinhamento) - 1);
                edit->alinhamento[sizeof(edit->alinhamento) - 1] = '\0';
            }
            printf("Personagem atualizado!\n");
            return;
        }
        edit = edit->prox;
    }
    printf("Personagem nao encontrado.\n");
}