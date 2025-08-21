//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM_BITS 32

void print_binary(unsigned int num, int num_bits) {
    for (int i = num_bits - 1; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
}

int main() {
    unsigned int num1 = 0b110010101011;
    unsigned int num2 = 0b101010110101;
    int num_bits = MAX_NUM_BITS;

    printf("Binary representation of num1: ");
    print_binary(num1, num_bits);
    printf("\n");

    printf("Binary representation of num2: ");
    print_binary(num2, num_bits);
    printf("\n");

    printf("Bitwise AND of num1 and num2: ");
    unsigned int bitwise_and = num1 & num2;
    print_binary(bitwise_and, num_bits);
    printf("\n");

    printf("Bitwise OR of num1 and num2: ");
    unsigned int bitwise_or = num1 | num2;
    print_binary(bitwise_or, num_bits);
    printf("\n");

    printf("Bitwise XOR of num1 and num2: ");
    unsigned int bitwise_xor = num1 ^ num2;
    print_binary(bitwise_xor, num_bits);
    printf("\n");

    printf("Bitwise NOT of num1: ");
    unsigned int bitwise_not = ~num1;
    print_binary(bitwise_not, num_bits);
    printf("\n");

    printf("Left shift of num1 by 2: ");
    unsigned int left_shift = num1 << 2;
    print_binary(left_shift, num_bits);
    printf("\n");

    printf("Right shift of num1 by 2: ");
    unsigned int right_shift = num1 >> 2;
    print_binary(right_shift, num_bits);
    printf("\n");

    return 0;
}