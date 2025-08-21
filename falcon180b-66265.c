//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define BIT_SET(var, bit) (var |= (1<<bit))
#define BIT_CLEAR(var, bit) (var &= ~(1<<bit))
#define BIT_TOGGLE(var, bit) (var ^= (1<<bit))
#define BIT_CHECK(var, bit) ((var & (1<<bit))!= 0)

void main() {
    int num1 = 0b10101010;
    int num2 = 0b01010101;
    int result;

    // Bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND of %d and %d is %d\n", num1, num2, result);

    // Bitwise OR operation
    result = num1 | num2;
    printf("Bitwise OR of %d and %d is %d\n", num1, num2, result);

    // Bitwise XOR operation
    result = num1 ^ num2;
    printf("Bitwise XOR of %d and %d is %d\n", num1, num2, result);

    // Bitwise NOT operation
    result = ~num1;
    printf("Bitwise NOT of %d is %d\n", num1, result);

    // Left shift operation
    result = num1 << 2;
    printf("Left shift of %d by 2 is %d\n", num1, result);

    // Right shift operation
    result = num1 >> 2;
    printf("Right shift of %d by 2 is %d\n", num1, result);

    // Bitwise AND with 1 (clears least significant bit)
    result = num1 & ~1;
    printf("Bitwise AND of %d and ~1 is %d\n", num1, result);

    // Bitwise OR with 1 (sets least significant bit)
    result = num1 | 1;
    printf("Bitwise OR of %d and 1 is %d\n", num1, result);

    // Bitwise XOR with 1 (toggles least significant bit)
    result = num1 ^ 1;
    printf("Bitwise XOR of %d and 1 is %d\n", num1, result);

    // Bitwise AND with 0 (clears all bits)
    result = num1 & 0;
    printf("Bitwise AND of %d and 0 is %d\n", num1, result);

    // Bitwise OR with 0 (sets all bits)
    result = num1 | 0;
    printf("Bitwise OR of %d and 0 is %d\n", num1, result);

    // Bitwise XOR with 0 (keeps the original value)
    result = num1 ^ 0;
    printf("Bitwise XOR of %d and 0 is %d\n", num1, result);

    // Check if a bit is set
    if (BIT_CHECK(num1, 3)) {
        printf("Bit 3 is set in %d\n", num1);
    } else {
        printf("Bit 3 is not set in %d\n", num1);
    }

    // Set a bit
    BIT_SET(num1, 4);
    printf("Bit 4 set in %d\n", num1);

    // Clear a bit
    BIT_CLEAR(num1, 5);
    printf("Bit 5 cleared in %d\n", num1);

    // Toggle a bit
    BIT_TOGGLE(num1, 6);
    printf("Bit 6 toggled in %d\n", num1);

    return 0;
}