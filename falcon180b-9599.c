//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: configurable
#include <stdio.h>

// Function to swap two numbers without using a third variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse a number using bit manipulation
int reverse(int num) {
    int reversed = 0;
    while (num!= 0) {
        reversed = (reversed << 1) | (num & 1);
        num >>= 1;
    }
    return reversed;
}

// Function to check if a number is a power of two
int isPowerOfTwo(int num) {
    if (num == 0) {
        return 0;
    }
    while (num!= 1) {
        if (num % 2!= 0) {
            return 0;
        }
        num >>= 1;
    }
    return 1;
}

// Function to set a specific bit in a number
int setBit(int num, int position) {
    return (num | (1 << position));
}

// Function to clear a specific bit in a number
int clearBit(int num, int position) {
    return (num & ~(1 << position));
}

// Function to toggle a specific bit in a number
int toggleBit(int num, int position) {
    return (num ^ (1 << position));
}

int main() {
    // Example usage of the functions
    int num1 = 5, num2 = 10, result;
    printf("Before swapping: num1 = %d, num2 = %d\n", num1, num2);
    swap(&num1, &num2);
    printf("After swapping: num1 = %d, num2 = %d\n", num1, num2);

    int reversedNum = reverse(num1);
    printf("Reversed number: %d\n", reversedNum);

    int isPower = isPowerOfTwo(num1);
    printf("Is %d a power of two? %s\n", num1, isPower? "Yes" : "No");

    int setBitNum = setBit(num1, 3);
    printf("Number with bit 3 set: %d\n", setBitNum);

    int clearBitNum = clearBit(num1, 3);
    printf("Number with bit 3 cleared: %d\n", clearBitNum);

    int toggleBitNum = toggleBit(num1, 3);
    printf("Number with bit 3 toggled: %d\n", toggleBitNum);

    return 0;
}