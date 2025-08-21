//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to count number of bits in a given integer
int count_bits(int num) {
    int count = 0;
    while (num > 0) {
        count++;
        num >>= 1;
    }
    return count;
}

// Function to reverse the bits of a given integer
int reverse_bits(int num) {
    int rev = 0;
    while (num > 0) {
        rev <<= 1;
        rev |= num & 1;
        num >>= 1;
    }
    return rev;
}

// Function to swap two integers without using a temporary variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to convert a decimal number to binary
void dec_to_bin(int dec) {
    int bin[32];
    int i = 0;
    while (dec > 0) {
        bin[i++] = dec % 2;
        dec /= 2;
    }
    for (int j = i - 1; j >= 0; j--) {
        printf("%d", bin[j]);
    }
}

int main() {
    srand(time(NULL));

    // Example usage of rand_num function
    int num1 = rand_num(1, 10);
    int num2 = rand_num(1, 10);
    printf("Random numbers: %d, %d\n", num1, num2);

    // Example usage of count_bits function
    printf("Number of bits in %d: %d\n", num1, count_bits(num1));

    // Example usage of reverse_bits function
    printf("Reverse of %d: %d\n", num1, reverse_bits(num1));

    // Example usage of swap function
    int a = 5, b = 10;
    printf("Before swap: a = %d, b = %d\n", a, b);
    swap(&a, &b);
    printf("After swap: a = %d, b = %d\n", a, b);

    // Example usage of dec_to_bin function
    printf("Binary representation of %d: ", num1);
    dec_to_bin(num1);
    printf("\n");

    return 0;
}