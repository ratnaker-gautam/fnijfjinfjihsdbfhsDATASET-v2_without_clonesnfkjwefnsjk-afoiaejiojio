//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: peaceful
#include <stdio.h>

#define SIZE 5

typedef struct {
    int data[SIZE];
    int mask;
} BitArray;

void initializeBitArray(BitArray *bitArray) {
    int i;
    for (i = 0; i < SIZE; i++) {
        bitArray->data[i] = 0;
    }
    bitArray->mask = ((1 << SIZE) - 1);
}

void setBit(BitArray *bitArray, int index) {
    if (index < 0 || index >= SIZE) {
        printf("Invalid index\n");
        return;
    }
    bitArray->data[index] |= (1 << index);
}

void clearBit(BitArray *bitArray, int index) {
    if (index < 0 || index >= SIZE) {
        printf("Invalid index\n");
        return;
    }
    bitArray->data[index] &= ~(1 << index);
}

void toggleBit(BitArray *bitArray, int index) {
    if (index < 0 || index >= SIZE) {
        printf("Invalid index\n");
        return;
    }
    bitArray->data[index] ^= (1 << index);
}

void printBitArray(BitArray bitArray) {
    int i;
    printf("Bit array: ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", (bitArray.data[i] & bitArray.mask) >> i);
    }
    printf("\n");
}

int main() {
    BitArray bitArray;
    int i;

    initializeBitArray(&bitArray);

    for (i = 0; i < SIZE; i++) {
        setBit(&bitArray, i);
        printf("Set bit %d: ", i);
        printBitArray(bitArray);

        clearBit(&bitArray, i);
        printf("Clear bit %d: ", i);
        printBitArray(bitArray);

        toggleBit(&bitArray, i);
        printf("Toggle bit %d: ", i);
        printBitArray(bitArray);
    }

    return 0;
}