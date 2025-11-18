#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 20

typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;

Componente torre[MAX];
int total = 0;
int comparacoes = 0;

void cadastrar() {
    if (total >= MAX) {
        printf("Torre completa!\n");
        return;
    }
    printf("Nome do componente: ");
    scanf(" %[^\n]", torre[total].nome);
    printf("Tipo: ");
    scanf(" %[^\n]", torre[total].tipo);
    printf("Prioridade (1-10): ");
    scanf("%d", &torre[total].prioridade);
    total++;
    printf("Componente adicionado!\n");
}

void listar() {
    printf("\n=== COMPONENTES DA TORRE ===\n");
    for (int i = 0; i < total; i++) {
        printf("%d. %s (%s) - Prioridade: %d\n", 
               i+1, torre[i].nome, torre[i].tipo, torre[i].prioridade);
    }
}

void bubbleSortNome() {
    comparacoes = 0;
    clock_t inicio = clock();
    
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            comparacoes++;
            if (strcmp(torre[j].nome, torre[j+1].nome) > 0) {
                Componente temp = torre[j];
                torre[j] = torre[j+1];
                torre[j+1] = temp;
            }
        }
    }
    
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    
    printf("\n[Bubble Sort] Comparacoes: %d | Tempo: %.6f s\n", comparacoes, tempo);
    listar();
}

void insertionSortTipo() {
    comparacoes = 0;
    clock_t inicio = clock();
    
    for (int i = 1; i < total; i++) {
        Componente chave = torre[i];
        int j = i - 1;
        
        while (j >= 0 && strcmp(torre[j].tipo, chave.tipo) > 0) {
            comparacoes++;
            torre[j + 1] = torre[j];
            j--;
        }
        if (j >= 0) comparacoes++;
        torre[j + 1] = chave;
    }
    
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    
    printf("\n[Insertion Sort] Comparacoes: %d | Tempo: %.6f s\n", comparacoes, tempo);
    listar();
}

void selectionSortPrioridade() {
    comparacoes = 0;
    clock_t inicio = clock();
    
    for (int i = 0; i < total - 1; i++) {
        int menor = i;
        for (int j = i + 1; j < total; j++) {
            comparacoes++;
            if (torre[j].prioridade < torre[menor].prioridade) {
                menor = j;
            }
        }
        if (menor != i) {
            Componente temp = torre[i];
            torre[i] = torre[menor];
            torre[menor] = temp;
        }
    }
    
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    
    printf("\n[Selection Sort] Comparacoes: %d | Tempo: %.6f s\n", comparacoes, tempo);
    listar();
}

void buscaBinaria() {
    char busca[30];
    printf("Buscar componente: ");
    scanf(" %[^\n]", busca);
    
    int inicio = 0, fim = total - 1;
    comparacoes = 0;
    
    while (inicio <= fim) {
        comparacoes++;
        int meio = (inicio + fim) / 2;
        int cmp = strcmp(torre[meio].nome, busca);
        
        if (cmp == 0) {
            printf("\nEncontrado! (%d comparacoes)\n", comparacoes);
            printf("Nome: %s | Tipo: %s | Prioridade: %d\n", 
                   torre[meio].nome, torre[meio].tipo, torre[meio].prioridade);
            return;
        }
        else if (cmp < 0) inicio = meio + 1;
        else fim = meio - 1;
    }
    printf("Componente nao encontrado (%d comparacoes)\n", comparacoes);
}

int main() {
    int opcao;
    
    printf("=== FREE FIRE - TORRE DE FUGA ===\n");
    
    do {
        printf("\n1. Cadastrar componente\n");
        printf("2. Listar componentes\n");
        printf("3. Ordenar por nome (Bubble Sort)\n");
        printf("4. Ordenar por tipo (Insertion Sort)\n");
        printf("5. Ordenar por prioridade (Selection Sort)\n");
        printf("6. Busca binaria (apos ordenar por nome)\n");
        printf("7. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1: cadastrar(); break;
            case 2: listar(); break;
            case 3: bubbleSortNome(); break;
            case 4: insertionSortTipo(); break;
            case 5: selectionSortPrioridade(); break;
            case 6: buscaBinaria(); break;
            case 7: printf("\nMissao concluida!\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 7);
    
    return 0;
}