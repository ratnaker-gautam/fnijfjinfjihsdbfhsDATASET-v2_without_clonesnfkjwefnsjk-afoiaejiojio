//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 256

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void generate_qr_code(char* data) {
    int i, j, k, l, size = strlen(data);
    int matrix[MAX_SIZE][MAX_SIZE];
    Node* head = NULL;

    for (i = 0; i < size; i++) {
        head = insert_node(head, data[i]);
    }

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            matrix[i][j] = 0;
        }
    }

    k = 0;
    l = 0;
    for (i = 0; i < size; i++) {
        Node* current = head;
        while (current) {
            if (current->data == data[i]) {
                matrix[k][l] = 1;
            }
            current = current->next;
        }
        k++;
        l++;
    }

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (matrix[i][j] == 1) {
                printf("X ");
            } else {
                printf("O ");
            }
        }
        printf("\n");
    }
}

void insert_node(Node* head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        Node* current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = newNode;
    }

    return head;
}

int main() {
    char data[] = "Hello, world!";
    generate_qr_code(data);

    return 0;
}