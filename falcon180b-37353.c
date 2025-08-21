//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: artistic
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

#define SIZE 16

void print_matrix(int matrix[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void print_binary(int num) {
    int i;
    for(i = 31; i >= 0; i--) {
        if(num & (1 << i)) {
            printf("1");
        } else {
            printf("0");
        }
    }
}

int main() {
    int matrix1[SIZE][SIZE] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
    int matrix2[SIZE][SIZE] = {{2, 4, 6, 8}, {10, 12, 14, 16}, {18, 20, 22, 24}, {26, 28, 30, 32}};
    int result[SIZE][SIZE];
    int i, j, k;

    // Bitwise AND
    printf("\nBitwise AND:\n");
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            result[i][j] = matrix1[i][j] & matrix2[i][j];
        }
    }
    print_matrix(result);

    // Bitwise OR
    printf("\nBitwise OR:\n");
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            result[i][j] = matrix1[i][j] | matrix2[i][j];
        }
    }
    print_matrix(result);

    // Bitwise XOR
    printf("\nBitwise XOR:\n");
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            result[i][j] = matrix1[i][j] ^ matrix2[i][j];
        }
    }
    print_matrix(result);

    // Bitwise NOT
    printf("\nBitwise NOT:\n");
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            result[i][j] = ~matrix1[i][j];
        }
    }
    print_matrix(result);

    // Bitwise Left Shift
    printf("\nBitwise Left Shift:\n");
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            result[i][j] = matrix1[i][j] << 2;
        }
    }
    print_matrix(result);

    // Bitwise Right Shift
    printf("\nBitwise Right Shift:\n");
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            result[i][j] = matrix1[i][j] >> 2;
        }
    }
    print_matrix(result);

    return 0;
}