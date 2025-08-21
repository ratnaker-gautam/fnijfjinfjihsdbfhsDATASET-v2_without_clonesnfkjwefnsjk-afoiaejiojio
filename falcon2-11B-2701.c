//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to multiply two matrices
void multiply(int m1[3][3], int m2[3][3], int result[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result[i][j] = 0;
            for (int k = 0; k < 3; k++) {
                result[i][j] += m1[i][k] * m2[k][j];
            }
        }
    }
}

// Function to add two matrices
void add(int m1[3][3], int m2[3][3], int result[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result[i][j] = m1[i][j] + m2[i][j];
        }
    }
}

int main() {
    // Define the first matrix
    int m1[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

    // Define the second matrix
    int m2[3][3] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};

    // Define the result matrix
    int result[3][3];

    // Multiply the matrices
    multiply(m1, m2, result);

    // Add the matrices
    add(m1, m2, result);

    // Print the result matrix
    printf("Result Matrix:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    return 0;
}