//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

int main() {
    int matrix1[SIZE][SIZE], matrix2[SIZE][SIZE], result[SIZE][SIZE];
    int i, j, k;
    char choice;

    //initialize matrices with random values
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            matrix1[i][j] = rand() % 100;
            matrix2[i][j] = rand() % 100;
        }
    }

    //print matrices
    printf("Matrix 1:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", matrix1[i][j]);
        }
        printf("\n");
    }

    printf("Matrix 2:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", matrix2[i][j]);
        }
        printf("\n");
    }

    //ask user for operation
    printf("Enter operation (A for addition, M for multiplication, T for transpose): ");
    scanf(" %c", &choice);

    switch (choice) {
        case 'A':
            //addition
            for (i = 0; i < SIZE; i++) {
                for (j = 0; j < SIZE; j++) {
                    result[i][j] = matrix1[i][j] + matrix2[i][j];
                }
            }
            break;
        case 'M':
            //multiplication
            for (i = 0; i < SIZE; i++) {
                for (j = 0; j < SIZE; j++) {
                    result[i][j] = 0;
                    for (k = 0; k < SIZE; k++) {
                        result[i][j] += matrix1[i][k] * matrix2[k][j];
                    }
                }
            }
            break;
        case 'T':
            //transpose
            for (i = 0; i < SIZE; i++) {
                for (j = 0; j < SIZE; j++) {
                    result[i][j] = matrix1[j][i];
                }
            }
            break;
        default:
            printf("Invalid operation.\n");
            return 0;
    }

    //print result
    printf("Result:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    return 0;
}