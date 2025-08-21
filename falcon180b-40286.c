//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Function to perform bitwise AND operation
void bitwise_and(int x, int y)
{
    printf("Bitwise AND of %d and %d is %d\n", x, y, x & y);
}

// Function to perform bitwise OR operation
void bitwise_or(int x, int y)
{
    printf("Bitwise OR of %d and %d is %d\n", x, y, x | y);
}

// Function to perform bitwise XOR operation
void bitwise_xor(int x, int y)
{
    printf("Bitwise XOR of %d and %d is %d\n", x, y, x ^ y);
}

// Function to perform bitwise NOT operation
void bitwise_not(int x)
{
    printf("Bitwise NOT of %d is %d\n", x, ~x);
}

// Function to perform bitwise left shift operation
void bitwise_left_shift(int x, int n)
{
    printf("Bitwise left shift of %d by %d is %d\n", x, n, x << n);
}

// Function to perform bitwise right shift operation
void bitwise_right_shift(int x, int n)
{
    printf("Bitwise right shift of %d by %d is %d\n", x, n, x >> n);
}

int main()
{
    int x = 10, y = 5;

    // Performing bitwise AND operation
    bitwise_and(x, y);

    // Performing bitwise OR operation
    bitwise_or(x, y);

    // Performing bitwise XOR operation
    bitwise_xor(x, y);

    // Performing bitwise NOT operation
    bitwise_not(x);

    // Performing bitwise left shift operation
    bitwise_left_shift(x, 2);

    // Performing bitwise right shift operation
    bitwise_right_shift(x, 2);

    return 0;
}