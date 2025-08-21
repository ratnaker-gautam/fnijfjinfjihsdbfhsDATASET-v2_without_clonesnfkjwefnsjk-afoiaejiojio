//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to swap the values of two variables without using a third variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse a string using bitwise operations
void reverseString(char* str) {
    int len = strlen(str);
    char* start = str;
    char* end = str + len - 1;

    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;

        start++;
        end--;
    }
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

int main() {
    int num1 = 10, num2 = 20;

    // Swap the values of num1 and num2 without using a third variable
    swap(&num1, &num2);
    printf("num1 = %d, num2 = %d\n", num1, num2);

    // Reverse a string using bitwise operations
    char str[] = "Hello, world!";
    reverseString(str);
    printf("Reversed string: %s\n", str);

    // Check if a number is a power of two
    int num3 = 8;
    if (isPowerOfTwo(num3)) {
        printf("%d is a power of two.\n", num3);
    } else {
        printf("%d is not a power of two.\n", num3);
    }

    // Count the number of set bits in an integer
    int num4 = 15;
    int setBits = countSetBits(num4);
    printf("Number of set bits in %d: %d\n", num4, setBits);

    return 0;
}