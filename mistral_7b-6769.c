//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int data;
    int row;
    int col;
    struct MatrixNode* next;
} MatrixNode;

typedef struct {
    int rows;
    int cols;
    MatrixNode* head;
} Matrix;

void initMatrix(Matrix* mat, int rows, int cols) {
    mat->rows = rows;
    mat->cols = cols;
    mat->head = NULL;
}

void addToMatrix(Matrix* mat, int data, int row, int col) {
    MatrixNode* newNode = (MatrixNode*)malloc(sizeof(MatrixNode));
    newNode->data = data;
    newNode->row = row;
    newNode->col = col;

    if (mat->head == NULL) {
        mat->head = newNode;
    } else {
        MatrixNode* current = mat->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void displayMatrix(Matrix mat) {
    MatrixNode* current = mat.head;
    int row = 0;

    printf("Row\tCol\tValue\n");
    while (current != NULL) {
        printf("%d\t%d\t%d\n", row, current->col, current->data);
        current = current->next;

        if (current != NULL && current->row == row + 1) {
            printf("---\t---");
            for (int j = 0; j < mat.cols; j++) {
                printf("\t%d", j);
            }
            printf("\n");
            row++;
        }
    }
}

int main() {
    Matrix myMatrix;
    initMatrix(&myMatrix, 3, 3);

    addToMatrix(&myMatrix, 1, 0, 0);
    addToMatrix(&myMatrix, 2, 0, 1);
    addToMatrix(&myMatrix, 3, 0, 2);
    addToMatrix(&myMatrix, 4, 1, 1);
    addToMatrix(&myMatrix, 5, 2, 1);
    addToMatrix(&myMatrix, 6, 2, 2);

    displayMatrix(myMatrix);

    return 0;
}