//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

// Function to swap two numbers
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to reverse a string
void reverse(char* str, int len) {
    for (int i = 0; i < len/2; i++) {
        char temp = str[i];
        str[i] = str[len-i-1];
        str[len-i-1] = temp;
    }
}

// Function to check if a number is a power of two
int isPowerOfTwo(int n) {
    if (n <= 0) {
        return 0;
    }
    while (n > 1) {
        if (n % 2!= 0) {
            return 0;
        }
        n /= 2;
    }
    return 1;
}

// Function to count the number of set bits in an integer
int countBits(int n) {
    int count = 0;
    while (n > 0) {
        if (n & 1) {
            count++;
        }
        n >>= 1;
    }
    return count;
}

int main() {
    int a = 10, b = 20;
    swap(&a, &b);
    printf("a = %d, b = %d\n", a, b);

    char str[] = "Hello, world!";
    reverse(str, strlen(str));
    printf("Reversed string: %s\n", str);

    int n = 16;
    if (isPowerOfTwo(n)) {
        printf("%d is a power of two.\n", n);
    } else {
        printf("%d is not a power of two.\n", n);
    }

    int m = 0b11010101;
    printf("Number of set bits in %d is %d.\n", m, countBits(m));

    return 0;
}