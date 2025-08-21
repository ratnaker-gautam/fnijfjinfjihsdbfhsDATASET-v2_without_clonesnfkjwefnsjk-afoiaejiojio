//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: single-threaded
#include <stdio.h>

// Function to swap two numbers without using a third variable
void swap(int *a, int *b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse a string using bitwise operations
void reverseString(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to check if a number is a power of two
int isPowerOfTwo(int n) {
    if (n <= 0) {
        return 0;
    }
    while (n % 2 == 0) {
        n /= 2;
    }
    return n == 1;
}

// Function to count the number of set bits in an integer
int countSetBits(int n) {
    int count = 0;
    while (n > 0) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}

int main() {
    int num1 = 10, num2 = 20;
    printf("Before swapping: num1 = %d, num2 = %d\n", num1, num2);
    swap(&num1, &num2);
    printf("After swapping: num1 = %d, num2 = %d\n", num1, num2);

    char str[] = "Hello, world!";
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
    printf("Number of set bits in %d: %d\n", m, countSetBits(m));

    return 0;
}