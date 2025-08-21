//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void surprise() {
    // Create a matrix of random numbers
    int matrix[SIZE][SIZE] = {
        { 3, 5, 9, 1, 7, 4, 0, 8, 2, 6 },
        { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20 },
        { 1, 3, 5, 7, 9, 11, 13, 15, 17, 19 },
        { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18 },
        { 9, 5, 1, 7, 3, 11, 15, 19, 21, 23 },
        { 8, 4, 0, 12, 16, 20, 24, 28, 32, 36 },
        { 7, 3, 1, 9, 5, 13, 17, 21, 25, 29 },
        { 6, 2, 0, 8, 4, 12, 16, 20, 24, 28 },
        { 5, 1, 7, 3, 9, 5, 1, 7, 3, 9 },
        { 4, 2, 0, 6, 8, 10, 12, 14, 16, 18 }
    };

    // Print the matrix
    printf("Matrix before: \n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Surprise!
    int row = rand() % SIZE;
    int col = rand() % SIZE;
    int temp = matrix[row][col];
    matrix[row][col] = 0;
    matrix[row][col] = temp;

    // Print the matrix after the surprise
    printf("Matrix after the surprise: \n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    surprise();
    return 0;
}