//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: unmistakable
#include <stdio.h>

// Function to swap two numbers without using third variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse a given number
int reverse(int num) {
    int reversed = 0;
    while (num!= 0) {
        reversed = (reversed << 1) | (num & 1);
        num >>= 1;
    }
    return reversed;
}

// Function to check if a number is power of two
int isPowerOfTwo(int num) {
    if (num <= 0)
        return 0;
    while (num % 2 == 0)
        num /= 2;
    return num == 1;
}

// Function to count number of set bits in an integer
int countSetBits(int num) {
    int count = 0;
    while (num > 0) {
        num &= (num - 1);
        count++;
    }
    return count;
}

int main() {
    // Example usage of bitwise operations
    int num1 = 10, num2 = 20;
    printf("Original numbers: %d and %d\n", num1, num2);
    swap(&num1, &num2);
    printf("Swapped numbers: %d and %d\n", num1, num2);
    int reversedNum1 = reverse(num1);
    printf("Reversed number 1: %d\n", reversedNum1);
    int reversedNum2 = reverse(num2);
    printf("Reversed number 2: %d\n", reversedNum2);
    printf("Is %d a power of two? %s\n", num1, isPowerOfTwo(num1)? "Yes" : "No");
    printf("Number of set bits in %d: %d\n", num1, countSetBits(num1));
    return 0;
}