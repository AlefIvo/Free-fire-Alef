#include <stdio.h>
#include <string.h>

#define MAX_ITENS 10

typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

Item inventario[MAX_ITENS];
int totalItens = 0;

void inserirItem() {
    if (totalItens >= MAX_ITENS) {
        printf("\nMochila cheia!\n");
        return;
    }
    
    printf("\n--- Adicionar Item ---\n");
    printf("Nome: ");
    scanf(" %[^\n]", inventario[totalItens].nome);
    printf("Tipo (arma/municao/cura): ");
    scanf(" %[^\n]", inventario[totalItens].tipo);
    printf("Quantidade: ");
    scanf("%d", &inventario[totalItens].quantidade);
    
    totalItens++;
    printf("\nItem adicionado!\n");
}

void removerItem() {
    char nome[30];
    printf("\nNome do item para remover: ");
    scanf(" %[^\n]", nome);
    
    for (int i = 0; i < totalItens; i++) {
        if (strcmp(inventario[i].nome, nome) == 0) {
            for (int j = i; j < totalItens - 1; j++) {
                inventario[j] = inventario[j + 1];
            }
            totalItens--;
            printf("\nItem removido!\n");
            return;
        }
    }
    printf("\nItem nao encontrado.\n");
}

void listarItens() {
    if (totalItens == 0) {
        printf("\nMochila vazia.\n");
        return;
    }
    
    printf("\n=== INVENTARIO ===\n");
    for (int i = 0; i < totalItens; i++) {
        printf("%d. %s (%s) - Qtd: %d\n", 
               i+1, inventario[i].nome, inventario[i].tipo, inventario[i].quantidade);
    }
}

void buscarItem() {
    char nome[30];
    printf("\nBuscar item: ");
    scanf(" %[^\n]", nome);
    
    for (int i = 0; i < totalItens; i++) {
        if (strcmp(inventario[i].nome, nome) == 0) {
            printf("\nEncontrado:\n");
            printf("Nome: %s\n", inventario[i].nome);
            printf("Tipo: %s\n", inventario[i].tipo);
            printf("Quantidade: %d\n", inventario[i].quantidade);
            return;
        }
    }
    printf("\nItem nao encontrado.\n");
}

int main() {
    int opcao;
    
    printf("=== FREE FIRE - INVENTARIO ===\n");
    
    do {
        printf("\n1. Adicionar item\n");
        printf("2. Remover item\n");
        printf("3. Listar itens\n");
        printf("4. Buscar item\n");
        printf("5. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1: inserirItem(); break;
            case 2: removerItem(); break;
            case 3: listarItens(); break;
            case 4: buscarItem(); break;
            case 5: printf("\nSaindo...\n"); break;
            default: printf("\nOpcao invalida!\n");
        }
    } while(opcao != 5);
    
    return 0;
}