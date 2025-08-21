//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: real-life
#include <stdio.h>

// Function to count the number of set bits in a given number
int count_bits(unsigned int num)
{
    int count = 0;
    while (num!= 0) {
        if (num & 1) {
            count++;
        }
        num >>= 1;
    }
    return count;
}

// Function to reverse the bits of a given number
unsigned int reverse_bits(unsigned int num)
{
    unsigned int reversed = 0;
    int shift = 0;
    while (num!= 0) {
        if (num & 1) {
            reversed |= 1 << shift;
        }
        num >>= 1;
        shift++;
    }
    return reversed;
}

// Function to swap the values of two variables without using a third variable
void swap(int *a, int *b)
{
    *a = *a + *b;
    *b = *a - *b;
    *a = *a - *b;
}

int main()
{
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b01010101;

    // Count the number of set bits in num1
    int set_bits = count_bits(num1);
    printf("Number of set bits in %u: %d\n", num1, set_bits);

    // Reverse the bits of num1
    unsigned int reversed_num1 = reverse_bits(num1);
    printf("Reversed bits of %u: %u\n", num1, reversed_num1);

    // Swap the values of num1 and num2 without using a third variable
    swap(&num1, &num2);
    printf("Swapped values of num1 and num2:\n");
    printf("num1 = %u\n", num1);
    printf("num2 = %u\n", num2);

    return 0;
}