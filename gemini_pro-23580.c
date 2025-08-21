//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: mathematical
#include <stdio.h>
#include <stdint.h>

int main()
{
    // We define the following constants for clarity
    #define A 0xAAAAAAAA
    #define B 0x55555555
    #define C 0x0F0F0F0F

    // The following variables will store the results of the bitwise operations
    uint32_t and_result;
    uint32_t or_result;
    uint32_t xor_result;
    uint32_t not_result;
    uint32_t left_shift_result;
    uint32_t right_shift_result;

    // Logical AND: Sets each bit in the result to 1 if both corresponding bits in the two operands are 1, otherwise 0.
    and_result = A & B;
    printf("The result of A & B (AND operation) is: %08X\n", and_result);

    // Logical OR: Sets each bit in the result to 1 if either of the corresponding bits in the two operands is 1, otherwise 0.
    or_result = A | B;
    printf("The result of A | B (OR operation) is: %08X\n", or_result);

    // Logical XOR: Sets each bit in the result to 1 if the corresponding bits in the two operands are different, otherwise 0.
    xor_result = A ^ B;
    printf("The result of A ^ B (XOR operation) is: %08X\n", xor_result);

    // Logical NOT: Inverts all the bits in the operand.
    not_result = ~A;
    printf("The result of ~A (NOT operation) is: %08X\n", not_result);

    // Left shift: Shifts the bits of the operand to the left by the specified number of bits.
    left_shift_result = A << 4;
    printf("The result of A << 4 (left shift by 4 bits) is: %08X\n", left_shift_result);

    // Right shift: Shifts the bits of the operand to the right by the specified number of bits.
    right_shift_result = A >> 2;
    printf("The result of A >> 2 (right shift by 2 bits) is: %08X\n", right_shift_result);

    // Bitwise Addition: Performs addition on each pair of corresponding bits in the two operands.
    uint32_t bitwise_addition_result = A + B;
    printf("The result of A + B (bitwise addition) is: %08X\n", bitwise_addition_result);

    // Bitwise Subtraction: Performs subtraction on each pair of corresponding bits in the two operands.
    uint32_t bitwise_subtraction_result = A - B;
    printf("The result of A - B (bitwise subtraction) is: %08X\n", bitwise_subtraction_result);

    // Bitwise Multiplication: Performs multiplication on each pair of corresponding bits in the two operands.
    uint32_t bitwise_multiplication_result = A * B;
    printf("The result of A * B (bitwise multiplication) is: %08X\n", bitwise_multiplication_result);

    // Bitwise Division: Performs division on each pair of corresponding bits in the two operands.
    uint32_t bitwise_division_result = A / B;
    printf("The result of A / B (bitwise division) is: %08X\n", bitwise_division_result);

    // Bitwise Modulus: Performs modulus operation on each pair of corresponding bits in the two operands.
    uint32_t bitwise_modulus_result = A % B;
    printf("The result of A %% B (bitwise modulus) is: %08X\n", bitwise_modulus_result);

    return 0;
}