//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: brave
#include <stdio.h>

#define SIZE 8

void bitwise_operations(int arr[], int n) {
    int i;

    // Left Shift Operation
    printf("After left shifting each element by 2 positions:\n");
    for (i = 0; i < n; i++) {
        arr[i] <<= 2;
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Right Shift Operation
    printf("After right shifting each element by 2 positions:\n");
    for (i = 0; i < n; i++) {
        arr[i] >>= 2;
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Bitwise AND Operation
    printf("After performing bitwise AND operation on each element:\n");
    int mask = 0b111;
    for (i = 0; i < n; i++) {
        arr[i] &= mask;
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Bitwise OR Operation
    printf("After performing bitwise OR operation on each element:\n");
    int or_mask = 0b011;
    for (i = 0; i < n; i++) {
        arr[i] |= or_mask;
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Bitwise XOR Operation
    printf("After performing bitwise XOR operation on each element:\n");
    int xor_mask = 0b101;
    for (i = 0; i < n; i++) {
        arr[i] ^= xor_mask;
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    bitwise_operations(arr, SIZE);
    return 0;
}