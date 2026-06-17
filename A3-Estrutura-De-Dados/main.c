#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CRECHES 11

typedef struct No {
    int destino;
    float distancia;
    struct No *prox;
} No;

char creches[MAX_CRECHES][50] = {
    "AmaroCavalcante",
    "JoanaTimoteo",
    "AnaReinaldo",
    "FranciscoPauloDeOliveira",
    "JoaoGama",
    "PedroFernandes",
    "HerculanoDeMelo",
    "HiginoRoberto",
    "PorfiroGabrielDosAnjos",
    "AntonioMartins",
    "JoseVicente"
};

int matriz[MAX_CRECHES][MAX_CRECHES];
No *lista[MAX_CRECHES];

int buscarIndice(char nome[]) {
    int i;

    for(i = 0; i < MAX_CRECHES; i++) {
        if(strcmp(nome, creches[i]) == 0)
            return i;
    }

    return -1;
}

void inserirConexao(int origem, int destino, float distancia) {

    No *novo = (No*) malloc(sizeof(No));

    novo->destino = destino;
    novo->distancia = distancia;
    novo->prox = lista[origem];

    lista[origem] = novo;

    matriz[origem][destino] = 1;
}

void carregarArquivo() {

    FILE *arq;

    char origem[50];
    char destino[50];
    float distancia;

    arq = fopen("grafo.txt", "r");

    if(arq == NULL) {
        printf("Erro ao abrir grafo.txt\n");
        return;
    }

    while(fscanf(arq,
                 "%49[^;];%49[^;];%f\n",
                 origem,
                 destino,
                 &distancia) == 3)
    {
        int o = buscarIndice(origem);
        int d = buscarIndice(destino);

        inserirConexao(o, d, distancia);
        inserirConexao(d, o, distancia);
    }

    fclose(arq);
}

void mostrarConexoes() {

    int i;

    printf("\n=== NUMERO DE CONEXOES ===\n\n");

    for(i = 0; i < MAX_CRECHES; i++) {

        int contador = 0;

        No *aux = lista[i];

        while(aux != NULL) {
            contador++;
            aux = aux->prox;
        }

        printf("%s -> %d conexoes\n",
               creches[i],
               contador);
    }
}

void listarConexoes(int indice) {

    No *aux = lista[indice];

    printf("\nConexoes de %s:\n\n",
           creches[indice]);

    while(aux != NULL) {

        printf("%s - %.1f km\n",
               creches[aux->destino],
               aux->distancia);

        aux = aux->prox;
    }
}

void consultarDistancia(int origem, int destino) {

    No *aux = lista[origem];

    while(aux != NULL) {

        if(aux->destino == destino) {

            printf("\nDistancia: %.1f km\n",
                   aux->distancia);

            return;
        }

        aux = aux->prox;
    }

    printf("\nNao existe conexao direta.\n");
}

void adicionarConexao() {

    char origem[50];
    char destino[50];
    float distancia;

    printf("Nome da creche de origem: ");
    scanf("%s", origem);

    printf("Nome da creche de destino: ");
    scanf("%s", destino);

    printf("Distancia: ");
    scanf("%f", &distancia);

    int o = buscarIndice(origem);
    int d = buscarIndice(destino);

    if(o == -1 || d == -1) {
        printf("Creche nao encontrada.\n");
        return;
    }

    inserirConexao(o, d, distancia);
    inserirConexao(d, o, distancia);

    printf("\nConexao adicionada com sucesso!\n");
}

int main() {

    int i;

    for(i = 0; i < MAX_CRECHES; i++) {
        lista[i] = NULL;
    }

    memset(matriz, 0, sizeof(matriz));

    carregarArquivo();

    int opcao;

    do {

        printf("\n");
        printf("===== MENU =====\n");
        printf("1 - Numero de conexoes\n");
        printf("2 - Listar conexoes de uma creche\n");
        printf("3 - Consultar distancia\n");
        printf("4 - Adicionar conexao\n");
        printf("5 - Sair\n");
        printf("Opcao: ");

        scanf("%d", &opcao);

        switch(opcao) {

            case 1:
                mostrarConexoes();
                break;

            case 2: {

                char nome[50];

                printf("Nome da creche: ");
                scanf("%s", nome);

                int indice = buscarIndice(nome);

                if(indice == -1)
                    printf("Creche nao encontrada.\n");
                else
                    listarConexoes(indice);

                break;
            }

            case 3: {

                char origem[50];
                char destino[50];

                printf("Origem: ");
                scanf("%s", origem);

                printf("Destino: ");
                scanf("%s", destino);

                int o = buscarIndice(origem);
                int d = buscarIndice(destino);

                if(o == -1 || d == -1)
                    printf("Creche nao encontrada.\n");
                else
                    consultarDistancia(o, d);

                break;
            }

            case 4:
                adicionarConexao();
                break;

            case 5:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while(opcao != 5);

    return 0;
}