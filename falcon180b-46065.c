//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to print binary representation of a number
void print_binary(unsigned int n) {
    int i = 32;
    while (i--) {
        printf("%d", (n >> i) & 1);
    }
}

int main() {
    unsigned int num1 = 0b10101010; // 170 in decimal
    unsigned int num2 = 0b01010101; // 85 in decimal

    // Bitwise OR operation
    unsigned int result1 = num1 | num2;
    printf("Bitwise OR of %s and %s is: ", "10101010", "01010101");
    print_binary(result1);
    printf("\n");

    // Bitwise AND operation
    unsigned int result2 = num1 & num2;
    printf("Bitwise AND of %s and %s is: ", "10101010", "01010101");
    print_binary(result2);
    printf("\n");

    // Bitwise XOR operation
    unsigned int result3 = num1 ^ num2;
    printf("Bitwise XOR of %s and %s is: ", "10101010", "01010101");
    print_binary(result3);
    printf("\n");

    // Left shift operation
    unsigned int result4 = num1 << 2;
    printf("Left shift of %s by 2 positions is: ", "10101010");
    print_binary(result4);
    printf("\n");

    // Right shift operation
    unsigned int result5 = num1 >> 2;
    printf("Right shift of %s by 2 positions is: ", "10101010");
    print_binary(result5);
    printf("\n");

    // Bitwise NOT operation
    unsigned int result6 = ~num1;
    printf("Bitwise NOT of %s is: ", "10101010");
    print_binary(result6);
    printf("\n");

    // Bitwise complement operation
    unsigned int result7 = num1 ^ 0xFFFFFFFF;
    printf("Bitwise complement of %s is: ", "10101010");
    print_binary(result7);
    printf("\n");

    return 0;
}