//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

typedef struct {
    int row;
    int col;
} Position;

void generate_matrix(int matrix[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            matrix[i][j] = rand() % 100;
        }
    }
}

void print_matrix(int matrix[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int matrix[ROWS][COLS];
    generate_matrix(matrix);
    print_matrix(matrix);

    Position pos1, pos2;
    printf("Enter position 1 (row, col): ");
    scanf("%d %d", &pos1.row, &pos1.col);
    printf("Enter position 2 (row, col): ");
    scanf("%d %d", &pos2.row, &pos2.col);

    int sum = 0;
    for (int i = pos1.row; i < pos2.row; ++i) {
        for (int j = pos1.col; j < pos2.col; ++j) {
            sum += matrix[i][j];
        }
    }
    printf("Sum of elements in the specified range: %d\n", sum);

    return 0;
}

//