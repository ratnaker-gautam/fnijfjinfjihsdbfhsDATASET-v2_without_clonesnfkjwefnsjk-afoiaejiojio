//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: future-proof
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

// Function to swap two numbers without using a temporary variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse a string using bitwise operations
void reverseString(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to check if a number is a power of two using bitwise operations
int isPowerOfTwo(int n) {
    if (n == 0) {
        return 0;
    }
    while (n!= 1) {
        if (n % 2!= 0) {
            return 0;
        }
        n /= 2;
    }
    return 1;
}

// Function to count the number of set bits in an integer using bitwise operations
int countSetBits(int n) {
    int count = 0;
    while (n!= 0) {
        n &= (n - 1);
        count++;
    }
    return count;
}

int main() {
    char str[] = "Hello, World!";
    printf("Original string: %s\n", str);
    reverseString(str);
    printf("Reversed string: %s\n", str);

    int n = 8;
    if (isPowerOfTwo(n)) {
        printf("%d is a power of two.\n", n);
    } else {
        printf("%d is not a power of two.\n", n);
    }

    int m = 0b101010;
    int numSetBits = countSetBits(m);
    printf("Number of set bits in %d (binary %s) is %d.\n", m, "101010", numSetBits);

    return 0;
}