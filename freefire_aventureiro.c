#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

typedef struct No {
    Item item;
    struct No* proximo;
} No;

// Vetor
Item vetor[20];
int totalVetor = 0;

// Lista encadeada
No* lista = NULL;

// Funções do vetor
void inserirVetor() {
    if (totalVetor >= 20) {
        printf("Vetor cheio!\n");
        return;
    }
    printf("Nome: ");
    scanf(" %[^\n]", vetor[totalVetor].nome);
    printf("Tipo: ");
    scanf(" %[^\n]", vetor[totalVetor].tipo);
    printf("Quantidade: ");
    scanf("%d", &vetor[totalVetor].quantidade);
    totalVetor++;
    printf("Item adicionado no vetor!\n");
}

void listarVetor() {
    printf("\n=== VETOR ===\n");
    for (int i = 0; i < totalVetor; i++) {
        printf("%d. %s (%s) - %d\n", i+1, vetor[i].nome, vetor[i].tipo, vetor[i].quantidade);
    }
}

void ordenarVetor() {
    for (int i = 0; i < totalVetor - 1; i++) {
        for (int j = 0; j < totalVetor - i - 1; j++) {
            if (strcmp(vetor[j].nome, vetor[j+1].nome) > 0) {
                Item temp = vetor[j];
                vetor[j] = vetor[j+1];
                vetor[j+1] = temp;
            }
        }
    }
    printf("Vetor ordenado!\n");
}

int buscaBinaria(char nome[]) {
    int inicio = 0, fim = totalVetor - 1;
    int comparacoes = 0;
    
    while (inicio <= fim) {
        comparacoes++;
        int meio = (inicio + fim) / 2;
        int cmp = strcmp(vetor[meio].nome, nome);
        
        if (cmp == 0) {
            printf("Encontrado em %d comparacoes!\n", comparacoes);
            printf("%s (%s) - %d\n", vetor[meio].nome, vetor[meio].tipo, vetor[meio].quantidade);
            return meio;
        }
        else if (cmp < 0) inicio = meio + 1;
        else fim = meio - 1;
    }
    printf("Nao encontrado (%d comparacoes)\n", comparacoes);
    return -1;
}

// Funções da lista encadeada
void inserirLista() {
    No* novo = (No*)malloc(sizeof(No));
    printf("Nome: ");
    scanf(" %[^\n]", novo->item.nome);
    printf("Tipo: ");
    scanf(" %[^\n]", novo->item.tipo);
    printf("Quantidade: ");
    scanf("%d", &novo->item.quantidade);
    novo->proximo = lista;
    lista = novo;
    printf("Item adicionado na lista!\n");
}

void listarLista() {
    printf("\n=== LISTA ENCADEADA ===\n");
    No* atual = lista;
    int i = 1;
    while (atual != NULL) {
        printf("%d. %s (%s) - %d\n", i++, atual->item.nome, atual->item.tipo, atual->item.quantidade);
        atual = atual->proximo;
    }
}

void buscarLista() {
    char nome[30];
    printf("Buscar: ");
    scanf(" %[^\n]", nome);
    
    No* atual = lista;
    int comparacoes = 0;
    while (atual != NULL) {
        comparacoes++;
        if (strcmp(atual->item.nome, nome) == 0) {
            printf("Encontrado em %d comparacoes!\n", comparacoes);
            printf("%s (%s) - %d\n", atual->item.nome, atual->item.tipo, atual->item.quantidade);
            return;
        }
        atual = atual->proximo;
    }
    printf("Nao encontrado (%d comparacoes)\n", comparacoes);
}

void liberarLista() {
    No* atual = lista;
    while (atual != NULL) {
        No* temp = atual;
        atual = atual->proximo;
        free(temp);
    }
}

int main() {
    int opcao;
    
    printf("=== FREE FIRE - VETOR VS LISTA ===\n");
    
    do {
        printf("\n--- VETOR ---\n");
        printf("1. Adicionar no vetor\n");
        printf("2. Listar vetor\n");
        printf("3. Ordenar vetor\n");
        printf("4. Busca binaria (vetor ordenado)\n");
        printf("\n--- LISTA ---\n");
        printf("5. Adicionar na lista\n");
        printf("6. Listar lista\n");
        printf("7. Buscar na lista\n");
        printf("\n8. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1: inserirVetor(); break;
            case 2: listarVetor(); break;
            case 3: ordenarVetor(); break;
            case 4: {
                char busca[30];
                printf("Buscar: ");
                scanf(" %[^\n]", busca);
                buscaBinaria(busca);
                break;
            }
            case 5: inserirLista(); break;
            case 6: listarLista(); break;
            case 7: buscarLista(); break;
            case 8: 
                liberarLista();
                printf("Saindo...\n");
                break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 8);
    
    return 0;
}