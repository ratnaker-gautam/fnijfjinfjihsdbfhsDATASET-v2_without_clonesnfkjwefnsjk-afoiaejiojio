//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 256

typedef struct Node {
    char data;
    struct Node* next;
} Node;

void generateQR(char* str) {
    Node* head = NULL;
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        Node* newNode = malloc(sizeof(Node));
        newNode->data = str[i];
        newNode->next = head;
        head = newNode;
    }

    // Convert the linked list into a QR code
    int size = (int)ceil((length + 1) / MAX_SIZE);
    char** matrix = malloc(size * MAX_SIZE * sizeof(char*));
    for (int r = 0; r < size; r++) {
        matrix[r] = malloc(MAX_SIZE * sizeof(char));
        for (int c = 0; c < MAX_SIZE; c++) {
            matrix[r][c] = 0;
        }
    }

    int i = 0;
    Node* current = head;
    while (current) {
        matrix[i / MAX_SIZE][i % MAX_SIZE] = current->data;
        i++;
        current = current->next;
    }

    // Print the QR code
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < MAX_SIZE; c++) {
            printf("%c ", matrix[r][c]);
        }
        printf("\n");
    }

    // Free memory
    for (int r = 0; r < size; r++) {
        free(matrix[r]);
    }
    free(matrix);
    free(head);
}

int main() {
    generateQR("Hello, world!");
    return 0;
}