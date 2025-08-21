//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: cheerful
#include <stdio.h>

// Function to swap two numbers without using third variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

int main() {
    int num1 = 10, num2 = 20;

    // Swapping two numbers
    printf("Before swapping: num1 = %d, num2 = %d\n", num1, num2);
    swap(&num1, &num2);
    printf("After swapping: num1 = %d, num2 = %d\n", num1, num2);

    // Finding the position of the rightmost set bit
    int num3 = 15;
    int pos = 0;
    while (num3 > 0) {
        num3 >>= 1;
        pos++;
    }
    printf("Position of the rightmost set bit in %d is %d\n", num3, pos);

    // Checking if a number is power of two
    int num4 = 8;
    if (num4 &&!(num4 & (num4 - 1)))
        printf("%d is a power of two\n", num4);
    else
        printf("%d is not a power of two\n", num4);

    // Setting a specific bit to 1
    int num5 = 5;
    int bit_pos = 2;
    int mask = 1 << bit_pos;
    num5 |= mask;
    printf("After setting bit at position %d to 1, num5 = %d\n", bit_pos, num5);

    // Clearing a specific bit
    int num6 = 15;
    int clear_pos = 3;
    mask = ~(1 << clear_pos);
    num6 &= mask;
    printf("After clearing bit at position %d, num6 = %d\n", clear_pos, num6);

    // Checking if a number is odd or even
    int num7 = 7;
    if (num7 & 1)
        printf("%d is odd\n", num7);
    else
        printf("%d is even\n", num7);

    // Reversing the bits of a number
    int num8 = 12345678;
    int rev = 0;
    while (num8 > 0) {
        rev = (rev << 1) | (num8 & 1);
        num8 >>= 1;
    }
    printf("Reversed bits of %d = %d\n", num8, rev);

    return 0;
}