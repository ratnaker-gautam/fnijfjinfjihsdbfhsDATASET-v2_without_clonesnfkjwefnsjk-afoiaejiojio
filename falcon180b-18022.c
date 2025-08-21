//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: inquisitive
#include <stdio.h>

// function to swap two numbers using bitwise XOR operator
void swap(int* a, int* b) {
    *a = *a ^ *b;
    *b = *a ^ *b;
    *a = *a ^ *b;
}

// function to reverse a number using bitwise operations
unsigned int reverse(unsigned int num) {
    unsigned int reversed = 0;
    while (num!= 0) {
        reversed = (reversed << 1) | (num & 1);
        num >>= 1;
    }
    return reversed;
}

// function to check if a number is a power of two using bitwise AND operator
int isPowerOfTwo(int num) {
    if (num <= 0)
        return 0;
    while (num!= 1) {
        if (num % 2!= 0)
            return 0;
        num /= 2;
    }
    return 1;
}

// function to count the number of set bits in an integer using bitwise AND operator
int countSetBits(int num) {
    int count = 0;
    while (num!= 0) {
        if (num & 1)
            count++;
        num >>= 1;
    }
    return count;
}

int main() {
    int num1 = 10, num2 = 20;
    printf("Before swapping: num1 = %d, num2 = %d\n", num1, num2);
    swap(&num1, &num2);
    printf("After swapping: num1 = %d, num2 = %d\n", num1, num2);

    unsigned int num3 = 12345678;
    printf("Original number: %u\n", num3);
    printf("Reversed number: %u\n", reverse(num3));

    int num4 = 16;
    if (isPowerOfTwo(num4))
        printf("%d is a power of two.\n", num4);
    else
        printf("%d is not a power of two.\n", num4);

    int num5 = 15;
    printf("Number of set bits in %d: %d\n", num5, countSetBits(num5));

    return 0;
}