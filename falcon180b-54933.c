//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {

    int a = 0b11010110; // 218 in decimal
    int b = 0b10101010; // 170 in decimal

    // Bitwise AND operation
    int result_and = a & b;
    printf("Bitwise AND operation: %d & %d = %d\n", a, b, result_and);

    // Bitwise OR operation
    int result_or = a | b;
    printf("Bitwise OR operation: %d | %d = %d\n", a, b, result_or);

    // Bitwise XOR operation
    int result_xor = a ^ b;
    printf("Bitwise XOR operation: %d ^ %d = %d\n", a, b, result_xor);

    // Bitwise NOT operation
    int result_not = ~a;
    printf("Bitwise NOT operation: ~%d = %d\n", a, result_not);

    // Bitwise left shift operation
    int result_left_shift = a << 2;
    printf("Bitwise left shift operation: %d << 2 = %d\n", a, result_left_shift);

    // Bitwise right shift operation
    int result_right_shift = a >> 2;
    printf("Bitwise right shift operation: %d >> 2 = %d\n", a, result_right_shift);

    // Bitwise complement operation
    int result_complement = ~(a | b);
    printf("Bitwise complement operation: ~(%d | %d) = %d\n", a, b, result_complement);

    // Bitwise AND with a constant
    int result_and_constant = a & 0b10101010;
    printf("Bitwise AND with a constant: %d & %d = %d\n", a, 0b10101010, result_and_constant);

    // Bitwise OR with a constant
    int result_or_constant = a | 0b10101010;
    printf("Bitwise OR with a constant: %d | %d = %d\n", a, 0b10101010, result_or_constant);

    // Bitwise XOR with a constant
    int result_xor_constant = a ^ 0b10101010;
    printf("Bitwise XOR with a constant: %d ^ %d = %d\n", a, 0b10101010, result_xor_constant);

    return 0;
}