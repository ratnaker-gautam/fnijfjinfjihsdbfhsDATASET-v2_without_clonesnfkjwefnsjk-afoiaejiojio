//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

// Global variables
int globalVar = 0;
unsigned char flag = 0;

// Struct definition
typedef struct {
    unsigned char bit1;
    unsigned char bit2;
    unsigned char bit3;
} BitFields;

// Function 1: Bitwise XOR on two integers
int xorInt(int a, int b) {
    int result = 0;

    for (int i = 0; i < 32; i++) {
        result |= (a & 1) ^ (b & 1);
        a >>= 1;
        b >>= 1;
    }

    return result;
}

// Function 2: Toggle all bits in a byte using bitwise NOT
void toggleAllBits(unsigned char *byte) {
    *byte = ~(*byte);
}

// Function 3: Set specific bits in a struct using bitwise OR
void setSpecificBits(BitFields *bits, unsigned char mask) {
    bits->bit1 |= mask & (1 << 0);
    bits->bit2 |= mask & (1 << 1);
    bits->bit3 |= mask & (1 << 2);
}

int main() {
    int num1 = 10, num2 = 20;
    unsigned char byte = 0x0F;
    BitFields myBits;

    // Function call examples
    globalVar = xorInt(num1, num2);
    printf("Global variable: %d\n", globalVar);

    toggleAllBits(&byte);
    printf("Toggled byte: 0x%X\n", byte);

    myBits.bit1 = 1;
    myBits.bit2 = 0;
    myBits.bit3 = 1;

    setSpecificBits(&myBits, 0b111);

    printf("Specific bits set: ");
    printf("Bit 1: %d, Bit 2: %d, Bit 3: %d\n", myBits.bit1, myBits.bit2, myBits.bit3);

    return 0;
}