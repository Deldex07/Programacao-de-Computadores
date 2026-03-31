#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct inventario {
    char nome[50];
    int raridade;
    int tipo;
    struct inventario *prox;
} inventario;

inventario* criarinventario(void);
void adicionar_item(inventario *lista, char *nome, int raridade, int tipo);
void carregar(inventario *lista);
void salvar(inventario *lista);
void imprimir(inventario *lista);
void liberar_inventario(inventario *lista);

int main(){
    inventario *lista = criarinventario();
    carregar(lista);
    imprimir(lista);
    salvar(lista);
    liberar_inventario(lista);
    return 0;
}

inventario* criarinventario(void){
    inventario *lista = (inventario *)malloc(sizeof(inventario));
    lista->prox = NULL;
    return lista;
}

void adicionar_item(inventario *lista, char *nome, int raridade, int tipo) {
    inventario *novo = (inventario *)malloc(sizeof(inventario));
    strcpy(novo->nome, nome);
    novo->raridade = raridade;
    novo->tipo = tipo;
    
    novo->prox = lista->prox;
    lista->prox = novo;
}

void carregar(inventario *lista) {
    FILE *f = fopen("inventario.bin", "rb");
    if (!f) return;

    while (1) {
        inventario *novo = (inventario *)malloc(sizeof(inventario));
        if (fread(novo, sizeof(inventario), 1, f) != 1) {
            free(novo);
            break;
        } 
        novo->prox = lista->prox; 
        lista->prox = novo;
    }
    fclose(f);
}

void salvar(inventario *lista){
    FILE *f = fopen("inventario.bin", "wb");
    if(!f){
        printf("Erro ao salvar arquivo\n");
        return;
    }
    inventario *p = lista->prox;
    while(p != NULL){
        fwrite(p, sizeof(inventario), 1, f);
        p = p->prox;
    }
    fclose(f);
}
void imprimir(inventario *lista){
    inventario *p = lista->prox;
    if (p == NULL)
    {
        printf("Lista vazia.\n");
        return;
    }
    while(p != NULL){
        printf("--- Item ---\n");
        printf("Nome: %s\n", p->nome);
        printf("Raridade: \n");
        switch(p->raridade){
            case 1:
                printf("Comum\n");
                break;
            case 2:
                printf("Incomum\n");
                break;
            case 3:
                printf("Raro\n");
                break;
            case 4:
                printf("Épico\n");
                break;
            case 5:
                printf("Lendário\n");
                break;
            default:
                printf("Desconecido\n");
        }
        printf("Tipo: \n");
        switch(p->tipo){
            case 1:
                printf("Arma\n");
                break;
            case 2:
                printf("Armadura\n");
                break;
            case 3:
                printf("Consumível\n");
                break;
            case 4:
                printf("Material\n");
                break;
            default:
                printf("Desconecido\n");
        }
        p = p->prox;
    }
}

void liberar_inventario(inventario *lista){
    inventario *p = lista;
    while(p != NULL){
        inventario *temp = p;
        p = p->prox;
        free(temp);
    }
}