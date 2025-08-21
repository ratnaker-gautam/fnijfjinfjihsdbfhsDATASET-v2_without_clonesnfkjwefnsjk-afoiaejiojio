//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Define two 32-bit unsigned integers
    unsigned int a = 0xABCDEF01;
    unsigned int b = 0x56789ABC;

    // Perform bitwise AND operation
    unsigned int andResult = a & b;
    printf("Bitwise AND (a & b): 0x%08X\n", andResult);

    // Perform bitwise OR operation
    unsigned int orResult = a | b;
    printf("Bitwise OR (a | b): 0x%08X\n", orResult);

    // Perform bitwise XOR operation
    unsigned int xorResult = a ^ b;
    printf("Bitwise XOR (a ^ b): 0x%08X\n", xorResult);

    // Perform bitwise NOT operation on a
    unsigned int notA = ~a;
    printf("Bitwise NOT (~a): 0x%08X\n", notA);

    // Perform bitwise left shift operation on a by 2 bits
    unsigned int leftShift = a << 2;
    printf("Bitwise Left Shift (a << 2): 0x%08X\n", leftShift);

    // Perform bitwise right shift operation on a by 2 bits
    unsigned int rightShift = a >> 2;
    printf("Bitwise Right Shift (a >> 2): 0x%08X\n", rightShift);

    // Perform bitwise bitwise rotation left operation on a by 2 bits
    unsigned int rol = (a << 2) | (a >> 30);
    printf("Bitwise Rotate Left (a << 2 | a >> 30): 0x%08X\n", rol);

    // Perform bitwise bitwise rotation right operation on a by 2 bits
    unsigned int ror = (a >> 2) | (a << 30);
    printf("Bitwise Rotate Right (a >> 2 | a << 30): 0x%08X\n", ror);

    // Perform bitwise bitwise clear operation on a
    unsigned int clear = a & 0x00000000;
    printf("Bitwise Clear (a & 0x00000000): 0x%08X\n", clear);

    // Perform bitwise bitwise set operation on a
    unsigned int set = a | 0xFFFFFFFF;
    printf("Bitwise Set (a | 0xFFFFFFFF): 0x%08X\n", set);

    // Perform bitwise bitwise flip operation on a
    unsigned int flip = a ^ 0xFFFFFFFF;
    printf("Bitwise Flip (a ^ 0xFFFFFFFF): 0x%08X\n", flip);

    // Perform bitwise bitwise count set bits operation on a
    int countSetBits = 0;
    for (int i = 0; i < 32; i++) {
        countSetBits += (a >> i) & 1;
    }
    printf("Bitwise Count Set Bits (a): %d\n", countSetBits);

    // Perform bitwise bitwise parity operation on a
    int parity = 0;
    for (int i = 0; i < 32; i++) {
        parity ^= (a >> i) & 1;
    }
    printf("Bitwise Parity (a): %d\n", parity);

    return 0;
}