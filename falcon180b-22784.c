//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Claude Shannon
#include <stdio.h>

#define NUM_BITS 16

void print_bits(unsigned int num) {
    for (int i = NUM_BITS - 1; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
}

void shift_left(unsigned int num, int shift_amount) {
    num = num << shift_amount;
    printf("Shifted left by %d: ", shift_amount);
    print_bits(num);
    printf("\n");
}

void shift_right(unsigned int num, int shift_amount) {
    num = num >> shift_amount;
    printf("Shifted right by %d: ", shift_amount);
    print_bits(num);
    printf("\n");
}

void bitwise_and(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 & num2;
    printf("Bitwise AND: ");
    print_bits(result);
    printf("\n");
}

void bitwise_or(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 | num2;
    printf("Bitwise OR: ");
    print_bits(result);
    printf("\n");
}

void bitwise_xor(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 ^ num2;
    printf("Bitwise XOR: ");
    print_bits(result);
    printf("\n");
}

void bitwise_not(unsigned int num) {
    unsigned int result = ~num;
    printf("Bitwise NOT: ");
    print_bits(result);
    printf("\n");
}

int main() {
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b11110000;

    // Shift left
    shift_left(num1, 2);
    shift_left(num2, 4);

    // Shift right
    shift_right(num1, 2);
    shift_right(num2, 4);

    // Bitwise AND
    bitwise_and(num1, num2);

    // Bitwise OR
    bitwise_or(num1, num2);

    // Bitwise XOR
    bitwise_xor(num1, num2);

    // Bitwise NOT
    bitwise_not(num1);

    return 0;
}