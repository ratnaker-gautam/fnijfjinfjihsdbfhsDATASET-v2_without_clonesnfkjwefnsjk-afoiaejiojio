//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

int main() {
    int arr1[SIZE], arr2[SIZE], result[SIZE];
    int i, j, k;

    for (i = 0; i < SIZE; i++) {
        arr1[i] = rand() % 256;
        arr2[i] = rand() % 256;
    }

    // Bitwise AND
    for (i = 0; i < SIZE; i++) {
        result[i] = arr1[i] & arr2[i];
        printf("%d & %d = %d\n", arr1[i], arr2[i], result[i]);
    }

    // Bitwise OR
    for (i = 0; i < SIZE; i++) {
        result[i] = arr1[i] | arr2[i];
        printf("%d | %d = %d\n", arr1[i], arr2[i], result[i]);
    }

    // Bitwise XOR
    for (i = 0; i < SIZE; i++) {
        result[i] = arr1[i] ^ arr2[i];
        printf("%d ^ %d = %d\n", arr1[i], arr2[i], result[i]);
    }

    // Bitwise NOT
    for (i = 0; i < SIZE; i++) {
        result[i] = ~arr1[i];
        printf("~%d = %d\n", arr1[i], result[i]);
    }

    // Bitwise shift left
    for (i = 0; i < SIZE; i++) {
        result[i] = arr1[i] << 2;
        printf("%d << 2 = %d\n", arr1[i], result[i]);
    }

    // Bitwise shift right
    for (i = 0; i < SIZE; i++) {
        result[i] = arr1[i] >> 2;
        printf("%d >> 2 = %d\n", arr1[i], result[i]);
    }

    return 0;
}