//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void generate_matrix(int mat[ROWS][COLS]);
void print_matrix(int mat[ROWS][COLS]);
int sum_matrix(int mat[ROWS][COLS]);

int main(void) {
    int mat[ROWS][COLS];
    int sum;

    srand(time(NULL));
    generate_matrix(mat);
    print_matrix(mat);
    sum = sum_matrix(mat);

    printf("Sum of matrix elements: %d\n", sum);

    return 0;
}

void generate_matrix(int mat[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            mat[i][j] = rand() % 100;
        }
    }
}

void print_matrix(int mat[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

int sum_matrix(int mat[ROWS][COLS]) {
    int i, j, sum = 0;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            sum += mat[i][j];
        }
    }

    return sum;
}