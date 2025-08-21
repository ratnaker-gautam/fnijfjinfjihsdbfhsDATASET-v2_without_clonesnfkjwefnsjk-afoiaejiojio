//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1024
#define BLACK 0
#define WHITE 1

typedef struct {
    int size;
    int **data;
} Matrix;

Matrix* createMatrix(int size) {
    Matrix *matrix = (Matrix*)malloc(sizeof(Matrix));
    matrix->size = size;
    matrix->data = (int**)malloc(sizeof(int*) * size);
    for (int i = 0; i < size; i++) {
        matrix->data[i] = (int*)malloc(sizeof(int) * size);
        for (int j = 0; j < size; j++) {
            matrix->data[i][j] = WHITE;
        }
    }
    return matrix;
}

void destroyMatrix(Matrix *matrix) {
    for (int i = 0; i < matrix->size; i++) {
        free(matrix->data[i]);
    }
    free(matrix->data);
    free(matrix);
}

void printMatrix(Matrix *matrix) {
    for (int i = 0; i < matrix->size; i++) {
        for (int j = 0; j < matrix->size; j++) {
            if (matrix->data[i][j] == BLACK) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int getModuleValue(int x, int y, int moduleSize) {
    return (x / moduleSize) % 2 == 0 && (y / moduleSize) % 2 == 0;
}

void setModuleValue(int x, int y, int moduleSize, Matrix *matrix) {
    int value = (x / moduleSize) % 2 == 0 && (y / moduleSize) % 2 == 0;
    matrix->data[y][x] = value? BLACK : WHITE;
}

int countBlackModules(Matrix *matrix) {
    int count = 0;
    for (int i = 0; i < matrix->size; i++) {
        for (int j = 0; j < matrix->size; j++) {
            if (matrix->data[i][j] == BLACK) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    char *data = "Hello, world!";
    int size = strlen(data);
    int moduleSize = MAX_SIZE / size;
    if (moduleSize < 1) {
        printf("Error: Data too large.\n");
        return 1;
    }
    Matrix *matrix = createMatrix(size);
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            setModuleValue(i, j, moduleSize, matrix);
        }
    }
    printMatrix(matrix);
    destroyMatrix(matrix);
    return 0;
}