//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to check if a number is a power of two
bool isPowerOfTwo(int n) {
    if (n <= 0) {
        return false;
    }
    while (n % 2 == 0) {
        n /= 2;
    }
    return n == 1;
}

// Function to count the number of set bits in an integer
int countSetBits(unsigned int n) {
    int count = 0;
    while (n > 0) {
        if (n & 1) {
            count++;
        }
        n >>= 1;
    }
    return count;
}

// Function to reverse the bits of an integer
unsigned int reverseBits(unsigned int n) {
    unsigned int reversed = 0;
    for (int i = 0; i < 32; i++) {
        reversed |= ((n >> i) & 1) << (31 - i);
    }
    return reversed;
}

// Function to check if two integers have the same number of set bits
bool sameSetBits(unsigned int n1, unsigned int n2) {
    return countSetBits(n1) == countSetBits(n2);
}

int main() {
    // Example usage
    int num1 = 42;
    int num2 = 23;
    if (isPowerOfTwo(num1)) {
        printf("%d is a power of two\n", num1);
    } else {
        printf("%d is not a power of two\n", num1);
    }
    int num3 = 0b10101010;
    int num4 = 0b11110000;
    if (sameSetBits(num3, num4)) {
        printf("num3 and num4 have the same number of set bits\n");
    } else {
        printf("num3 and num4 do not have the same number of set bits\n");
    }
    unsigned int num5 = 0b10101010;
    unsigned int num6 = reverseBits(num5);
    printf("num5: %u\n", num5);
    printf("num6 (reversed bits): %u\n", num6);
    return 0;
}