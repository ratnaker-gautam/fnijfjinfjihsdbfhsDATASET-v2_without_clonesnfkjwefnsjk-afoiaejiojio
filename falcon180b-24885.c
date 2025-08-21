//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Function to generate a random number
int generateRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to perform bitwise operations
void bitwiseOperations(int num1, int num2) {
    printf("Bitwise Operations:\n");
    printf("---------------------\n");

    // Bitwise AND
    printf("Bitwise AND: %d\n", num1 & num2);

    // Bitwise OR
    printf("Bitwise OR: %d\n", num1 | num2);

    // Bitwise XOR
    printf("Bitwise XOR: %d\n", num1 ^ num2);

    // Bitwise NOT
    printf("Bitwise NOT: %d\n", ~num1);

    // Bitwise Left Shift
    printf("Bitwise Left Shift: %d\n", num1 << 2);

    // Bitwise Right Shift
    printf("Bitwise Right Shift: %d\n", num1 >> 2);
}

// Function to generate a random matrix
void generateRandomMatrix(int matrix[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            matrix[i][j] = generateRandomNumber(1, 10);
        }
    }
}

// Function to print a matrix
void printMatrix(int matrix[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));

    int matrix1[MAX_SIZE][MAX_SIZE], matrix2[MAX_SIZE][MAX_SIZE];
    generateRandomMatrix(matrix1);
    generateRandomMatrix(matrix2);

    printf("Matrix 1:\n");
    printMatrix(matrix1);

    printf("Matrix 2:\n");
    printMatrix(matrix2);

    printf("Bitwise Operations:\n");
    bitwiseOperations(matrix1[0][0], matrix2[0][0]);

    return 0;
}