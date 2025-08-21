//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_NUM 10

typedef struct {
    int row;
    int col;
} position;

int **initializeMatrix(int rows, int cols) {
    int **matrix;
    int i, j;

    matrix = (int **) calloc(rows, sizeof(int *));
    for (i = 0; i < rows; i++) {
        matrix[i] = (int *) calloc(cols, sizeof(int));
        for (j = 0; j < cols; j++) {
            matrix[i][j] = rand() % MAX_NUM;
        }
    }

    return matrix;
}

void printMatrix(int **matrix, int rows, int cols) {
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void findMax(int **matrix, int rows, int cols, int *max, position *pos_max) {
    int i, j, current_max;

    *max = matrix[0][0];
    (*pos_max).row = 0;
    (*pos_max).col = 0;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (matrix[i][j] > *max) {
                *max = matrix[i][j];
                (*pos_max).row = i;
                (*pos_max).col = j;
            }
        }
    }
}

void swap(int **matrix, int row1, int col1, int row2, int col2) {
    int temp = matrix[row1][col1];
    matrix[row1][col1] = matrix[row2][col2];
    matrix[row2][col2] = temp;
}

void bubbleSort(int **matrix, int rows, int cols) {
    int i, j, temp;
    position pos_max;
    int max;

    for (i = 0; i < rows - 1; i++) {
        findMax(matrix, rows, cols, &max, &pos_max);
        swap(matrix, i, cols - 1, pos_max.row, pos_max.col);
        for (j = i + 1; j < rows; j++) {
            if (matrix[j][cols - 1] < matrix[i][cols - 1]) {
                swap(matrix, i, cols - 1, j, cols - 1);
            }
        }
    }
}

int main() {
    int **matrix;
    int rows, cols;

    srand(time(NULL));

    printf("Enter number of rows and columns: ");
    scanf("%d %d", &rows, &cols);

    if (rows > COLS) {
        printf("Invalid input. Rows cannot be greater than columns.\n");
        return -1;
    }

    matrix = initializeMatrix(rows, cols);
    printf("Generated matrix:\n");
    printMatrix(matrix, rows, cols);

    bubbleSort(matrix, rows, cols);
    printf("Sorted matrix:\n");
    printMatrix(matrix, rows, cols);

    freeMatrix(matrix, rows);

    return 0;
}

void freeMatrix(int **matrix, int rows) {
    int i;

    for (i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
}