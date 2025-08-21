//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: automated
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define SIZE 10

typedef struct {
    uint32_t value;
    uint32_t mask;
} BitMask;

void generateMasks(BitMask masks[], uint32_t bitPattern) {
    for (int i = 0; i < SIZE; i++) {
        masks[i].value = 1 << i;
        masks[i].mask = bitPattern & masks[i].value;
    }
}

void printBitwiseResults(const char *description, uint32_t number, BitMask masks[]) {
    printf("\n%s:\n", description);
    for (int i = 0; i < SIZE; i++) {
        printf("Bit %d: Number = %d, Mask = %d, Result = %d\n", i, number, masks[i].mask, number & masks[i].mask);
    }
}

int main() {
    uint32_t number = 0b0111110111110111;

    BitMask masks[SIZE];

    generateMasks(masks, number);

    printBitwiseResults("Original Number", number, masks);

    number &= ~masks[4].mask; // Clear bit 4
    number |= masks[5].mask; // Set bit 5

    printBitwiseResults("After Clearing Bit 4 and Setting Bit 5", number, masks);

    number ^= masks[1].mask; // XOR with bit 1

    printBitwiseResults("After XORing with Bit 1", number, masks);

    number <<= 2; // Shift left by 2 bits

    printBitwiseResults("After Shifting Left by 2 bits", number, masks);

    number >>= 3; // Shift right by 3 bits

    printBitwiseResults("After Shifting Right by 3 bits", number, masks);

    number ^= 0b11111111; // XOR with all bits set

    printBitwiseResults("After XORing with all bits set", number, masks);

    number &= masks[0].mask; // AND with bit 0

    printBitwiseResults("After ANDing with Bit 0", number, masks);

    number |= masks[7].mask; // OR with bit 7

    printBitwiseResults("After ORing with Bit 7", number, masks);

    number ^= 0b11110000; // XOR with bits 4-7 set

    printBitwiseResults("After XORing with bits 4-7 set", number, masks);

    return 0;
}