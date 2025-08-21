//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Claude Shannon
#include <stdio.h>

#define N 8

// Function to perform bitwise AND operation
void bitwise_and(int a, int b) {
    int result = 0;
    int i;
    for (i = 0; i < N; i++) {
        if ((a >> i) & 1 && (b >> i) & 1) {
            result |= (1 << i);
        }
    }
    printf("Bitwise AND: %d\n", result);
}

// Function to perform bitwise OR operation
void bitwise_or(int a, int b) {
    int result = 0;
    int i;
    for (i = 0; i < N; i++) {
        if ((a >> i) & 1 || (b >> i) & 1) {
            result |= (1 << i);
        }
    }
    printf("Bitwise OR: %d\n", result);
}

// Function to perform bitwise XOR operation
void bitwise_xor(int a, int b) {
    int result = 0;
    int i;
    for (i = 0; i < N; i++) {
        if ((a >> i) & 1 ^ (b >> i) & 1) {
            result |= (1 << i);
        }
    }
    printf("Bitwise XOR: %d\n", result);
}

// Function to perform bitwise NOT operation
void bitwise_not(int a) {
    int result = 0;
    int i;
    for (i = 0; i < N; i++) {
        if ((a >> i) & 1) {
            result |= ~(1 << i);
        }
    }
    printf("Bitwise NOT: %d\n", result);
}

// Function to perform bitwise shift left operation
void bitwise_left_shift(int a, int n) {
    int result = a << n;
    printf("Bitwise left shift by %d: %d\n", n, result);
}

// Function to perform bitwise shift right operation
void bitwise_right_shift(int a, int n) {
    int result = a >> n;
    printf("Bitwise right shift by %d: %d\n", n, result);
}

int main() {
    int a = 0b10101010;
    int b = 0b11110000;

    printf("Bitwise AND\n");
    bitwise_and(a, b);

    printf("\nBitwise OR\n");
    bitwise_or(a, b);

    printf("\nBitwise XOR\n");
    bitwise_xor(a, b);

    printf("\nBitwise NOT\n");
    bitwise_not(a);

    printf("\nBitwise left shift by 2\n");
    bitwise_left_shift(a, 2);

    printf("\nBitwise right shift by 2\n");
    bitwise_right_shift(b, 2);

    return 0;
}