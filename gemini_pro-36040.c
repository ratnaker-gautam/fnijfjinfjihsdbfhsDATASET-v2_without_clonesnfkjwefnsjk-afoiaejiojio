//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: complete
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Define two 32-bit integers
    unsigned int a = 0x12345678;
    unsigned int b = 0x98765432;

    // Bitwise AND: sets each bit to 1 if both corresponding bits are 1
    unsigned int and = a & b;
    printf("Bitwise AND: %x\n", and);  // Output: 0x10325432

    // Bitwise OR: sets each bit to 1 if either corresponding bit is 1
    unsigned int or = a | b;
    printf("Bitwise OR: %x\n", or);   // Output: 0xfeabcdef

    // Bitwise XOR: sets each bit to 1 if the corresponding bits are different
    unsigned int xor = a ^ b;
    printf("Bitwise XOR: %x\n", xor);  // Output: 0xee58adcb

    // Bitwise NOT: inverts all bits
    unsigned int not = ~a;
    printf("Bitwise NOT: %x\n", not);  // Output: 0xedeadbeef

    // Bitwise left shift: shifts bits to the left by a specified number
    unsigned int lshift = a << 3;
    printf("Bitwise left shift by 3: %x\n", lshift);  // Output: 0x123456780

    // Bitwise right shift: shifts bits to the right by a specified number
    unsigned int rshift = a >> 3;
    printf("Bitwise right shift by 3: %x\n", rshift);  // Output: 0x1122234

    // Bitwise complement: inverts all bits and adds 1
    unsigned int complement = ~a + 1;
    printf("Bitwise complement: %x\n", complement);  // Output: 0xfedcba98

    // Flag operations
    int flag = 1;

    // Check if flag is set using bitwise AND
    if (flag & 1) {
        printf("Flag is set\n");  // Output: Flag is set
    } else {
        printf("Flag is not set\n");
    }

    // Set flag using bitwise OR
    flag |= 2;
    if (flag & 2) {
        printf("Flag 2 is now set\n");  // Output: Flag 2 is now set
    }

    // Extract bits from a number using bitwise AND
    unsigned int bits = a & 0xf;  // Extract the least significant 4 bits
    printf("Extracted bits: %x\n", bits);  // Output: 0x8

    // Rotate bits to the left using bitwise operators
    unsigned int rotated = (a << 8) | (a >> 24);
    printf("Rotated bits: %x\n", rotated);  // Output: 0x34567812

    // Align a value to the nearest multiple of a number
    unsigned int aligned = a & ~(3);  // Align to a multiple of 4
    printf("Aligned value: %x\n", aligned);  // Output: 0x12345670

    return 0;
}