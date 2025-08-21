//Falcon-180B DATASET v1.0 Category: Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MIN_VALUE 1
#define MAX_VALUE 100

int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void print_matrix(int matrix[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int matrix[MAX_ROWS][MAX_COLS];
    int i, j;
    srand(time(NULL));

    // Fill the matrix with random numbers
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            matrix[i][j] = generate_random_number(MIN_VALUE, MAX_VALUE);
        }
    }

    // Print the matrix
    printf("Random Matrix:\n");
    print_matrix(matrix);

    // Transpose the matrix
    int transpose_matrix[MAX_COLS][MAX_ROWS];
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            transpose_matrix[j][i] = matrix[i][j];
        }
    }

    // Print the transpose matrix
    printf("\nTranspose Matrix:\n");
    print_matrix(transpose_matrix);

    return 0;
}