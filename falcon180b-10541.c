//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: retro
#include <stdio.h>

#define BIT_SIZE 8

// Function to print binary representation of a number
void print_binary(int num) {
    for (int i = BIT_SIZE - 1; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
}

int main() {
    // Example usage of bitwise operators
    int a = 0b1101;
    int b = 0b0011;

    printf("a = %d (binary: ", a);
    print_binary(a);
    printf("\n");

    printf("b = %d (binary: ", b);
    print_binary(b);
    printf("\n");

    // Bitwise AND
    int and_result = a & b;
    printf("AND result: %d (binary: ", and_result);
    print_binary(and_result);
    printf("\n");

    // Bitwise OR
    int or_result = a | b;
    printf("OR result: %d (binary: ", or_result);
    print_binary(or_result);
    printf("\n");

    // Bitwise XOR
    int xor_result = a ^ b;
    printf("XOR result: %d (binary: ", xor_result);
    print_binary(xor_result);
    printf("\n");

    // Bitwise NOT
    int not_result = ~a;
    printf("NOT result: %d (binary: ", not_result);
    print_binary(not_result);
    printf("\n");

    // Bitwise left shift
    int left_shift_result = a << 2;
    printf("Left shift result: %d (binary: ", left_shift_result);
    print_binary(left_shift_result);
    printf("\n");

    // Bitwise right shift
    int right_shift_result = a >> 2;
    printf("Right shift result: %d (binary: ", right_shift_result);
    print_binary(right_shift_result);
    printf("\n");

    return 0;
}