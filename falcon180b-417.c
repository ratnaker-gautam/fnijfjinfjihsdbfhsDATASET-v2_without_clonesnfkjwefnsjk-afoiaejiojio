//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: innovative
#include <stdio.h>

#define SIZE 8

// function to count the number of set bits in a given integer
int count_set_bits(int n) {
    int count = 0;
    while (n!= 0) {
        if (n & 1) {
            count++;
        }
        n >>= 1;
    }
    return count;
}

int main() {
    int arr[SIZE] = {0, 1, 2, 3, 4, 5, 6, 7};

    // print the original array
    printf("Original array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // count the number of set bits in each element of the array
    printf("Number of set bits in each element:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", count_set_bits(arr[i]));
    }
    printf("\n");

    // perform bitwise AND operation on all elements of the array
    int result = arr[0];
    for (int i = 1; i < SIZE; i++) {
        result &= arr[i];
    }
    printf("Bitwise AND of all elements: %d\n", result);

    // perform bitwise OR operation on all elements of the array
    result = arr[0];
    for (int i = 1; i < SIZE; i++) {
        result |= arr[i];
    }
    printf("Bitwise OR of all elements: %d\n", result);

    // perform bitwise XOR operation on all elements of the array
    result = arr[0];
    for (int i = 1; i < SIZE; i++) {
        result ^= arr[i];
    }
    printf("Bitwise XOR of all elements: %d\n", result);

    // perform bitwise left shift operation on all elements of the array
    printf("Left shift of all elements:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i] << 2);
    }
    printf("\n");

    // perform bitwise right shift operation on all elements of the array
    printf("Right shift of all elements:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i] >> 2);
    }
    printf("\n");

    return 0;
}