//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 5
#define MAX_COLS 5

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef Node* List;

typedef struct Matrix {
    List rows[MAX_ROWS];
} Matrix;

void print_list(List list) {
    Node* current = list;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

void print_matrix(Matrix matrix) {
    for (int i = 0; i < MAX_ROWS; i++) {
        printf("[");
        print_list(matrix.rows[i]);
        if (i < MAX_ROWS - 1) {
            printf("]\n");
        }
    }
}

void create_matrix(Matrix* matrix) {
    for (int i = 0; i < MAX_ROWS; i++) {
        matrix->rows[i] = NULL;
    }
}

void append_to_list(List* list, int data) {
    Node* new_node = malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = *list;
    *list = new_node;
}

void set_matrix_element(Matrix* matrix, int row, int col, int value) {
    if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS) {
        if (matrix->rows[row] == NULL) {
            matrix->rows[row] = malloc(sizeof(Node));
            matrix->rows[row]->data = value;
            matrix->rows[row]->next = NULL;
        } else {
            Node* current = matrix->rows[row];
            while (current->next != NULL) {
                current = current->next;
            }
            current->next = malloc(sizeof(Node));
            current->next->data = value;
            current->next->next = NULL;
        }
    }
}

int main() {
    Matrix matrix;
    create_matrix(&matrix);

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            set_matrix_element(&matrix, i, j, j + 1);
        }
    }

    print_matrix(matrix);

    return 0;
}