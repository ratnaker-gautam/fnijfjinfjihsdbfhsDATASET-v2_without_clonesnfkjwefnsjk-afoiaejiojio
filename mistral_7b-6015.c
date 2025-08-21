//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: Cryptic
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define SIZE 8
#define SHIFT 3

typedef struct {
    uint8_t data[SIZE];
} myBitfield;

void setBit(myBitfield* bitfield, uint32_t index) {
    index >>= SHIFT;
    bitfield->data[index / 8] |= (1 << index % 8);
}

bool getBit(const myBitfield* bitfield, uint32_t index) {
    index >>= SHIFT;
    return (bool) (bitfield->data[index / 8] & (1 << index % 8));
}

void printBitfield(const myBitfield* bitfield) {
    int i;
    for (i = 0; i < SIZE; i++) {
        printf("%02x", bitfield->data[i]);
        if (i != SIZE - 1)
            printf(" ");
    }
    printf("\n");
}

int main() {
    myBitfield bitfield;
    int i;

    for (i = 0; i < SIZE; i++)
        bitfield.data[i] = 0;

    setBit(&bitfield, 1);
    setBit(&bitfield, 5);
    setBit(&bitfield, 11);

    printBitfield(&bitfield);

    for (i = 0; i < 16; i++) {
        if (getBit(&bitfield, i)) {
            printf("Bit %d is set.\n", i);
        }
    }

    return 0;
}