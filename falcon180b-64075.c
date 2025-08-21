//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: invasive
#include <stdio.h>

/* This function performs bitwise AND operation on two given numbers */
unsigned int bitwise_and(unsigned int num1, unsigned int num2)
{
    return num1 & num2;
}

/* This function performs bitwise OR operation on two given numbers */
unsigned int bitwise_or(unsigned int num1, unsigned int num2)
{
    return num1 | num2;
}

/* This function performs bitwise XOR operation on two given numbers */
unsigned int bitwise_xor(unsigned int num1, unsigned int num2)
{
    return num1 ^ num2;
}

/* This function performs bitwise NOT operation on a given number */
unsigned int bitwise_not(unsigned int num)
{
    return ~num;
}

/* This function performs bitwise left shift operation on a given number */
unsigned int bitwise_left_shift(unsigned int num, int shift)
{
    return num << shift;
}

/* This function performs bitwise right shift operation on a given number */
unsigned int bitwise_right_shift(unsigned int num, int shift)
{
    return num >> shift;
}

int main()
{
    /* Example usage of bitwise functions */
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b11010011;

    printf("Bitwise AND: %u\n", bitwise_and(num1, num2));
    printf("Bitwise OR: %u\n", bitwise_or(num1, num2));
    printf("Bitwise XOR: %u\n", bitwise_xor(num1, num2));
    printf("Bitwise NOT: %u\n", bitwise_not(num1));
    printf("Bitwise left shift by 2: %u\n", bitwise_left_shift(num1, 2));
    printf("Bitwise right shift by 2: %u\n", bitwise_right_shift(num1, 2));

    return 0;
}