#include <stdio.h>
#include <stdlib.h>

struct concreto{
    int tipo;
    float cimento;
    float areia;
    float pedra;
    float agua;
    float rendimento;
    struct concreto *prox;
};

struct concretagem{
    int tipo;
    float largura;
    float comprimento;
    float altura;
    struct concretagem *prox;
};

typedef struct concreto celula_concreto;
typedef struct concretagem celula_concretagem;

int main(){
    int qtd_concreto, qtd_concretagem;
    float total_cimento = 0, total_areia = 0, total_pedra = 0, total_agua = 0;

    celula_concreto *lista_concreto = NULL;
    celula_concretagem *lista_concretagem = NULL;

    FILE *f = fopen("concretagem.txt", "r");
    if (!f){
        printf("Erro ao abrir arquivo\n");
        return 0;
    }

    fscanf(f, "%d", &qtd_concreto);

    for(int i = 0; i < qtd_concreto; i++){
        celula_concreto *c = (celula_concreto *)malloc(sizeof(celula_concreto));
        if(!c){
            printf("Erro de memoria\n");
            fclose(f);
            return 0;
        }

        c->tipo = i + 1;
        fscanf(f, "%f %f %f %f %f",
               &c->cimento,
               &c->areia,
               &c->pedra,
               &c->agua,
               &c->rendimento);

        c->prox = lista_concreto;
        lista_concreto = c;
    }

    fscanf(f, "%d", &qtd_concretagem);

    for(int i = 0; i < qtd_concretagem; i++){
        celula_concretagem *o = (celula_concretagem *)malloc(sizeof(celula_concretagem));
        if(!o){
            printf("Erro de memoria\n");
            fclose(f);
            return 0;
        }

        fscanf(f, "%d %f %f %f",
               &o->tipo,
               &o->largura,
               &o->comprimento,
               &o->altura);

        o->prox = lista_concretagem;
        lista_concretagem = o;
    }

    fclose(f);

    for(celula_concretagem *o = lista_concretagem; o != NULL; o = o->prox){

        float volume = o->largura * o->comprimento * o->altura;

        for(celula_concreto *c = lista_concreto; c != NULL; c = c->prox){

            if(c->tipo == o->tipo){

                float fator = volume / c->rendimento;

                total_cimento += fator * c->cimento;
                total_areia   += fator * c->areia;
                total_pedra   += fator * c->pedra;
                total_agua    += fator * c->agua;

                break;
            }
        }
    }

    FILE *save = fopen("saida.txt", "w");
    if(!save){
        printf("Erro ao criar arquivo de saida\n");
        return 0;
    }

    fprintf(save, "Cimento: %.2f sacos\n", total_cimento);
    fprintf(save, "Areia: %.2f latas\n", total_areia);
    fprintf(save, "Pedra: %.2f latas\n", total_pedra);
    fprintf(save, "Agua: %.2f latas\n", total_agua);

    fclose(save);

    return 0;
}