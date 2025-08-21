//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define some constant values for our matrices
#define MATRIX_ROCK 1
#define MATRIX_PAPA 2
#define MATRIX_JAM 3

// Define our matrices
int matrix_rock[MATRIX_ROCK][MATRIX_ROCK] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
};

int matrix_papa[MATRIX_PAPA][MATRIX_PAPA] = {
    {10, 20, 30},
    {40, 50, 60},
    {70, 80, 90}
};

int matrix_jam[MATRIX_JAM][MATRIX_JAM] = {
    {100, 200, 300},
    {400, 500, 600},
    {700, 800, 900}
};

// Define some matrix operations
void matrix_rock_out(int matrix[MATRIX_ROCK][MATRIX_ROCK]) {
    int i, j;
    for (i = 0; i < MATRIX_ROCK; i++) {
        for (j = 0; j < MATRIX_ROCK; j++) {
            if (matrix[i][j] == 1) {
                matrix[i][j] *= 2;
            }
        }
    }
}

void matrix_papa_party(int matrix[MATRIX_PAPA][MATRIX_PAPA]) {
    int i, j;
    for (i = 0; i < MATRIX_PAPA; i++) {
        for (j = 0; j < MATRIX_PAPA; j++) {
            if (matrix[i][j] % 2 == 0) {
                matrix[i][j] *= 3;
            }
        }
    }
}

void matrix_jam_jive(int matrix[MATRIX_JAM][MATRIX_JAM]) {
    int i, j;
    for (i = 0; i < MATRIX_JAM; i++) {
        for (j = 0; j < MATRIX_JAM; j++) {
            if (matrix[i][j] > 500) {
                matrix[i][j] -= 100;
            }
        }
    }
}

int main() {
    // Perform some matrix operations
    matrix_rock_out(matrix_rock);
    matrix_papa_party(matrix_papa);
    matrix_jam_jive(matrix_jam);

    // Print our results
    for (int i = 0; i < MATRIX_ROCK; i++) {
        for (int j = 0; j < MATRIX_ROCK; j++) {
            printf("%d ", matrix_rock[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    for (int i = 0; i < MATRIX_PAPA; i++) {
        for (int j = 0; j < MATRIX_PAPA; j++) {
            printf("%d ", matrix_papa[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    for (int i = 0; i < MATRIX_JAM; i++) {
        for (int j = 0; j < MATRIX_JAM; j++) {
            printf("%d ", matrix_jam[i][j]);
        }
        printf("\n");
    }

    return 0;
}