//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Function to swap two numbers without using a third variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse a string using bitwise operations
void reverseString(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to count the number of set bits in an integer
int countSetBits(int num) {
    int count = 0;
    while (num > 0) {
        if (num & 1) {
            count++;
        }
        num >>= 1;
    }
    return count;
}

// Function to check if a number is a power of two
int isPowerOfTwo(int num) {
    if (num <= 0) {
        return 0;
    }
    while (num % 2 == 0) {
        num /= 2;
    }
    return num == 1;
}

int main() {
    int num1 = 10;
    int num2 = 20;
    printf("Before swapping: num1 = %d, num2 = %d\n", num1, num2);
    swap(&num1, &num2);
    printf("After swapping: num1 = %d, num2 = %d\n", num1, num2);

    char str[] = "Hello, world! ";
    reverseString(str);
    printf("Reversed string: %s\n", str);

    int count = countSetBits(7);
    printf("Number of set bits in 7: %d\n", count);

    int isPower = isPowerOfTwo(8);
    printf("Is 8 a power of two? %s\n", isPower? "Yes" : "No");

    return 0;
}