//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define NUM_ELEMENTS 10

int main() {
    int i, j, k;
    int arr[NUM_ELEMENTS];
    int bitwise_result;

    // Initialize the array with random values
    for (i = 0; i < NUM_ELEMENTS; i++) {
        arr[i] = rand() % 256;
    }

    // Print the original array
    printf("Original array: ");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Bitwise AND operation
    printf("Bitwise AND operation:\n");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        bitwise_result = arr[i] & 0x7F;
        printf("%d & 0x7F = %d\n", arr[i], bitwise_result);
    }

    // Bitwise OR operation
    printf("Bitwise OR operation:\n");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        bitwise_result = arr[i] | 0x80;
        printf("%d | 0x80 = %d\n", arr[i], bitwise_result);
    }

    // Bitwise XOR operation
    printf("Bitwise XOR operation:\n");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        bitwise_result = arr[i] ^ 0x55;
        printf("%d ^ 0x55 = %d\n", arr[i], bitwise_result);
    }

    // Bitwise NOT operation
    printf("Bitwise NOT operation:\n");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        bitwise_result = ~arr[i];
        printf("~%d = %d\n", arr[i], bitwise_result);
    }

    // Bitwise left shift operation
    printf("Bitwise left shift operation:\n");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        bitwise_result = arr[i] << 3;
        printf("%d << 3 = %d\n", arr[i], bitwise_result);
    }

    // Bitwise right shift operation
    printf("Bitwise right shift operation:\n");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        bitwise_result = arr[i] >> 2;
        printf("%d >> 2 = %d\n", arr[i], bitwise_result);
    }

    return 0;
}