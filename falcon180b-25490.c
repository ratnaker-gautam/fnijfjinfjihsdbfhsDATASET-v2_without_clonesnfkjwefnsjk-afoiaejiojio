//Falcon-180B DATASET v1.0 Category: Data mining ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

typedef struct {
    int row;
    int col;
    int value;
} Cell;

void generateRandomMatrix(int rows, int cols, Cell matrix[rows][cols]) {
    srand(time(NULL));

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j].value = rand() % 10;
        }
    }
}

void printMatrix(int rows, int cols, Cell matrix[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j].value);
        }
        printf("\n");
    }
}

void sortMatrixByValue(int rows, int cols, Cell matrix[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols - 1; j++) {
            for (int k = j + 1; k < cols; k++) {
                if (matrix[i][j].value > matrix[i][k].value) {
                    Cell temp = matrix[i][j];
                    matrix[i][j] = matrix[i][k];
                    matrix[i][k] = temp;
                }
            }
        }
    }
}

int main() {
    int rows, cols;

    printf("Enter the number of rows: ");
    scanf("%d", &rows);

    printf("Enter the number of columns: ");
    scanf("%d", &cols);

    Cell matrix[rows][cols];

    generateRandomMatrix(rows, cols, matrix);
    printMatrix(rows, cols, matrix);

    sortMatrixByValue(rows, cols, matrix);

    printf("\nSorted matrix:\n");
    printMatrix(rows, cols, matrix);

    return 0;
}