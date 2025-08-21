//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: cheerful
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define NUM_BITS 8

int main() {
    uint8_t num1 = 0b10101010; // binary number
    uint8_t num2 = 0b01010101; // binary number
    uint8_t result;

    // Bitwise OR operation
    result = num1 | num2;
    printf("Bitwise OR: %d\n", result);

    // Bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND: %d\n", result);

    // Bitwise XOR operation
    result = num1 ^ num2;
    printf("Bitwise XOR: %d\n", result);

    // Bitwise NOT operation
    result = ~num1;
    printf("Bitwise NOT: %d\n", result);

    // Bitwise shift left operation
    result = num1 << 2;
    printf("Bitwise shift left by 2: %d\n", result);

    // Bitwise shift right operation
    result = num1 >> 2;
    printf("Bitwise shift right by 2: %d\n", result);

    // Bitwise rotation left operation
    result = (num1 << 2) | (num1 >> 6);
    printf("Bitwise rotation left by 2: %d\n", result);

    // Bitwise rotation right operation
    result = (num1 >> 2) | (num1 << 6);
    printf("Bitwise rotation right by 2: %d\n", result);

    // Check if a number is a power of 2
    bool is_power_of_2 = false;
    if ((num1 & (num1 - 1)) == 0) {
        is_power_of_2 = true;
    }
    printf("Is %d a power of 2? %s\n", num1, is_power_of_2? "Yes" : "No");

    // Convert binary to decimal
    int decimal = 0;
    for (int i = NUM_BITS - 1; i >= 0; i--) {
        decimal += (num1 >> i) & 1;
    }
    printf("Decimal equivalent of %d: %d\n", num1, decimal);

    // Convert decimal to binary
    uint8_t binary[NUM_BITS];
    for (int i = NUM_BITS - 1; i >= 0; i--) {
        binary[i] = decimal % 2;
        decimal /= 2;
    }
    printf("Binary equivalent of %d: %d\n", decimal, (int)binary[0]);

    return 0;
}