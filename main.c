#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the Node structure
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        fprintf(stderr, "Erro: falha ao alocar memória\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to insert at the end
void insertAtEnd(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    struct Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void swapNodes(struct Node** head, int x, int y) {
    if (x == y) return;

    struct Node *prevX = NULL, *currX = *head;
    struct Node *prevY = NULL, *currY = *head;

    while (currX && currX->data != x) {
        prevX = currX;
        currX = currX->next;
    }

    while (currY && currY->data != y) {
        prevY = currY;
        currY = currY->next;
    }

    if (currX == NULL || currY == NULL) return;

    if (prevX != NULL)
        prevX->next = currY;
    else
        *head = currY;

    if (prevY != NULL)
        prevY->next = currX;
    else
        *head = currX;

    struct Node* temp = currY->next;
    currY->next = currX->next;
    currX->next = temp;
}


void freeList(struct Node* head) {
    struct Node* temp;
    while (head) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <tamanho_da_lista>\n", argv[0]);
        return 1;
    }

    // Converte argumento para inteiro
    char* end;
    long N_long = strtol(argv[1], &end, 10);
    if (*end != '\0' || N_long <= 0 || N_long > 10000000) {
        fprintf(stderr, "Erro: <tamanho_da_lista> deve ser um inteiro positivo (recomendado <= 10^7)\n");
        return 1;
    }
    int N = (int)N_long;

    struct Node* head = NULL;

    // Gera lista com N elementos
    for (int i = 0; i < N; i++) {
        insertAtEnd(&head, i);
    }

    // Escolhe dois elementos para trocar (garante que estejam na lista)
    int x = (N > 1000) ? 1234 : (N > 10 ? 5 : 0);
    int y = (N > 1000) ? 9876 : (N > 10 ? N/2 : (N-1 > 0 ? N-1 : 0));

    // Mede tempo da operação swap
    // Mede tempo da operação swap
    clock_t start = clock();
    swapNodes(&head, x, y);
    clock_t stop = clock();  // <<<<< NÃO use "end"

    double tempo = (double)(stop - start) / CLOCKS_PER_SEC;
    printf("Metrica: %f\n", tempo);

    // IMPRIME APENAS A MÉTRICA NO FORMATO ESPERADO
    printf("Metrica: %f\n", tempo);

    // Libera memória
    freeList(head);
    return 0;
}