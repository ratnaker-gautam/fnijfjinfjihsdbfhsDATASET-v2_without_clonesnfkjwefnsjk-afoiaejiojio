//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: modular
#include <stdio.h>

// Function to perform bitwise AND operation
unsigned int bitwise_and(unsigned int num1, unsigned int num2)
{
    return num1 & num2;
}

// Function to perform bitwise OR operation
unsigned int bitwise_or(unsigned int num1, unsigned int num2)
{
    return num1 | num2;
}

// Function to perform bitwise XOR operation
unsigned int bitwise_xor(unsigned int num1, unsigned int num2)
{
    return num1 ^ num2;
}

// Function to perform bitwise NOT operation
unsigned int bitwise_not(unsigned int num)
{
    return ~num;
}

// Function to perform bitwise left shift operation
unsigned int bitwise_left_shift(unsigned int num, int shift)
{
    return num << shift;
}

// Function to perform bitwise right shift operation
unsigned int bitwise_right_shift(unsigned int num, int shift)
{
    return num >> shift;
}

int main()
{
    unsigned int num1, num2, result;
    int shift;

    // Perform bitwise AND operation
    printf("Bitwise AND operation:\n");
    num1 = 0b11010101;
    num2 = 0b10101010;
    result = bitwise_and(num1, num2);
    printf("Result: %u\n", result);

    // Perform bitwise OR operation
    printf("\nBitwise OR operation:\n");
    num1 = 0b11010101;
    num2 = 0b10101010;
    result = bitwise_or(num1, num2);
    printf("Result: %u\n", result);

    // Perform bitwise XOR operation
    printf("\nBitwise XOR operation:\n");
    num1 = 0b11010101;
    num2 = 0b10101010;
    result = bitwise_xor(num1, num2);
    printf("Result: %u\n", result);

    // Perform bitwise NOT operation
    printf("\nBitwise NOT operation:\n");
    num1 = 0b11010101;
    result = bitwise_not(num1);
    printf("Result: %u\n", result);

    // Perform bitwise left shift operation
    printf("\nBitwise left shift operation:\n");
    num1 = 0b11010101;
    shift = 3;
    result = bitwise_left_shift(num1, shift);
    printf("Result: %u\n", result);

    // Perform bitwise right shift operation
    printf("\nBitwise right shift operation:\n");
    num1 = 0b11010101;
    shift = 3;
    result = bitwise_right_shift(num1, shift);
    printf("Result: %u\n", result);

    return 0;
}