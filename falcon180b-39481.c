//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

void init(int arr[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 256;
    }
}

void print_array(int arr[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bitwise_operations(int arr[SIZE]) {
    // Bitwise AND
    for (int i = 0; i < SIZE; i++) {
        arr[i] &= 0x7F;
    }

    // Bitwise OR
    for (int i = 0; i < SIZE; i++) {
        arr[i] |= 0x80;
    }

    // Bitwise XOR
    for (int i = 0; i < SIZE; i++) {
        arr[i] ^= 0x40;
    }

    // Bitwise NOT
    for (int i = 0; i < SIZE; i++) {
        arr[i] = ~arr[i];
    }

    // Left shift
    for (int i = 0; i < SIZE; i++) {
        arr[i] <<= 2;
    }

    // Right shift
    for (int i = 0; i < SIZE; i++) {
        arr[i] >>= 2;
    }
}

int main() {
    int arr[SIZE];
    init(arr);
    print_array(arr);
    bitwise_operations(arr);
    print_array(arr);
    return 0;
}