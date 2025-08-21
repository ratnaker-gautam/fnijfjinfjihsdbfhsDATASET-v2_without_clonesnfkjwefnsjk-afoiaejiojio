//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TRUE    1
#define FALSE   0

#define BIT_SET(x, n) (x |= (1 << (n)))
#define BIT_CLEAR(x, n) (x &= ~(1 << (n)))
#define BIT_TEST(x, n) ((x >> (n)) & 1)

void print_bits(unsigned int x, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        printf("%d", BIT_TEST(x, n - 1 - i));
    }
}

int main()
{
    unsigned int num1 = 0x12345678;
    unsigned int num2 = 0x87654321;

    // Bitwise OR
    unsigned int result_or = num1 | num2;
    printf("Bitwise OR: ");
    print_bits(result_or, 32);
    printf("\n");

    // Bitwise AND
    unsigned int result_and = num1 & num2;
    printf("Bitwise AND: ");
    print_bits(result_and, 32);
    printf("\n");

    // Bitwise XOR
    unsigned int result_xor = num1 ^ num2;
    printf("Bitwise XOR: ");
    print_bits(result_xor, 32);
    printf("\n");

    // Bitwise NOT
    unsigned int result_not = ~num1;
    printf("Bitwise NOT: ");
    print_bits(result_not, 32);
    printf("\n");

    // Bitwise Shift Left
    unsigned int result_left = num1 << 4;
    printf("Bitwise Shift Left: ");
    print_bits(result_left, 32);
    printf("\n");

    // Bitwise Shift Right
    unsigned int result_right = num1 >> 4;
    printf("Bitwise Shift Right: ");
    print_bits(result_right, 32);
    printf("\n");

    // Bitwise Rotate Left
    unsigned int result_rotate_left = (num1 << 4) | (num1 >> 28);
    printf("Bitwise Rotate Left: ");
    print_bits(result_rotate_left, 32);
    printf("\n");

    // Bitwise Rotate Right
    unsigned int result_rotate_right = (num1 >> 4) | (num1 << 28);
    printf("Bitwise Rotate Right: ");
    print_bits(result_rotate_right, 32);
    printf("\n");

    return 0;
}