//Falcon2-11B DATASET v1.0 Category: Bitwise operations ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

// Function to get the ith bit of a number
int getBit(int n, int i)
{
    int mask = 1 << i;
    return (n & mask) > 0;
}

// Function to set the ith bit of a number
void setBit(int *n, int i)
{
    *n |= (1 << i);
}

// Function to clear the ith bit of a number
void clearBit(int *n, int i)
{
    *n &= ~(1 << i);
}

// Function to flip the ith bit of a number
void flipBit(int *n, int i)
{
    *n ^= (1 << i);
}

// Function to get the sum of two numbers, bitwise XOR
int bitwiseXor(int a, int b)
{
    return a ^ b;
}

// Function to get the difference of two numbers, bitwise AND
int bitwiseAnd(int a, int b)
{
    return a & b;
}

// Function to get the product of two numbers, bitwise OR
int bitwiseOr(int a, int b)
{
    return a | b;
}

int main()
{
    // Example usage
    int a = 5;
    int b = 7;

    printf("a: %d\n", a);
    printf("b: %d\n", b);

    // Get the ith bit of a number
    printf("Bit %d of a: %d\n", 3, getBit(a, 3));

    // Set the ith bit of a number
    setBit(&a, 3);
    printf("Updated a: %d\n", a);

    // Clear the ith bit of a number
    clearBit(&a, 3);
    printf("Cleared a: %d\n", a);

    // Flip the ith bit of a number
    flipBit(&a, 3);
    printf("Flipped a: %d\n", a);

    // Get the sum of two numbers, bitwise XOR
    printf("a ^ b: %d\n", bitwiseXor(a, b));

    // Get the difference of two numbers, bitwise AND
    printf("a & b: %d\n", bitwiseAnd(a, b));

    // Get the product of two numbers, bitwise OR
    printf("a | b: %d\n", bitwiseOr(a, b));

    return 0;
}