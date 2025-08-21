//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: interoperable
#include <stdio.h>
#include <stdint.h>

int main() {
    // Declare a 32-bit unsigned integer
    uint32_t number = 0x12345678;

    // Print the original number
    printf("Original number: %x\n", number);

    // Perform bitwise AND operation with 0x00ff00ff
    // This will set all odd bits to 0
    number &= 0x00ff00ff;

    // Print the result of the AND operation
    printf("After AND operation: %x\n", number);

    // Perform bitwise OR operation with 0xff00ff00
    // This will set all even bits to 1
    number |= 0xff00ff00;

    // Print the result of the OR operation
    printf("After OR operation: %x\n", number);

    // Perform bitwise XOR operation with 0x55555555
    // This will toggle all bits
    number ^= 0x55555555;

    // Print the result of the XOR operation
    printf("After XOR operation: %x\n", number);

    // Perform bitwise NOT operation
    // This will invert all bits
    number = ~number;

    // Print the result of the NOT operation
    printf("After NOT operation: %x\n", number);

    // Perform bitwise left shift operation by 8 bits
    // This will shift all bits 8 positions to the left
    number <<= 8;

    // Print the result of the left shift operation
    printf("After left shift operation: %x\n", number);

    // Perform bitwise right shift operation by 8 bits
    // This will shift all bits 8 positions to the right
    number >>= 8;

    // Print the result of the right shift operation
    printf("After right shift operation: %x\n", number);

    return 0;
}