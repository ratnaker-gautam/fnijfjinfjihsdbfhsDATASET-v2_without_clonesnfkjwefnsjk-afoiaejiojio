//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function prototypes
void bitwise_operations(void);

int main(void) {
    bitwise_operations();
    return 0;
}

// Bitwise operations
void bitwise_operations(void) {
    int num1 = 0b10101010;
    int num2 = 0b11110000;
    int result;

    // Bitwise AND
    result = num1 & num2;
    printf("Bitwise AND: %d\n", result);

    // Bitwise OR
    result = num1 | num2;
    printf("Bitwise OR: %d\n", result);

    // Bitwise XOR
    result = num1 ^ num2;
    printf("Bitwise XOR: %d\n", result);

    // Bitwise NOT
    result = ~num1;
    printf("Bitwise NOT: %d\n", result);

    // Bitwise left shift
    result = num1 << 2;
    printf("Bitwise left shift by 2: %d\n", result);

    // Bitwise right shift
    result = num1 >> 2;
    printf("Bitwise right shift by 2: %d\n", result);

    // Bitwise right shift with sign extension
    result = num1 >> 4;
    printf("Bitwise right shift with sign extension: %d\n", result);

    // Bitwise right shift with zero fill
    result = num1 >> 4;
    printf("Bitwise right shift with zero fill: %d\n", result);

    // Bitwise operations on individual bits
    num1 = 0b10101010;
    num2 = 0b00000110;
    result = (num1 & num2) | (num1 ^ num2);
    printf("Bitwise operations on individual bits: %d\n", result);

    // Bitwise operations on multiple bits
    num1 = 0b10101010;
    num2 = 0b00000110;
    result = (num1 & 0b11111100) | (num2 & 0b00000011);
    printf("Bitwise operations on multiple bits: %d\n", result);

    // Bitwise operations on characters
    char ch1 = 'a';
    char ch2 = 'b';
    result = ch1 | ch2;
    printf("Bitwise OR on characters: %c\n", result);

    // Bitwise operations on integers
    int num3 = 0b10101010;
    int num4 = 0b11110000;
    result = (num3 & num4) | (num3 ^ num4);
    printf("Bitwise operations on integers: %d\n", result);
}