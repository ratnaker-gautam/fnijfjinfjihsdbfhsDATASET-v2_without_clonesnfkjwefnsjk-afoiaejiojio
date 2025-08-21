//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: configurable
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define BIT_SIZE 8
#define DATA_SIZE (sizeof(uint8_t) * BIT_SIZE / 8)

typedef struct {
    uint8_t data[DATA_SIZE];
    size_t size;
} BitArray;

void init_bitarray(BitArray* bitarr) {
    bitarr->size = 0;
    memset(bitarr->data, 0, DATA_SIZE);
}

void set_bit(BitArray* bitarr, size_t index) {
    size_t byte_index = index / 8;
    size_t bit_index = index % 8;
    bitarr->data[byte_index] |= (1 << bit_index);
    bitarr->size++;
}

int get_bit(const BitArray* bitarr, size_t index) {
    size_t byte_index = index / 8;
    size_t bit_index = index % 8;
    int value = (int)(bitarr->data[byte_index] & (1 << bit_index));
    return value >> bit_index;
}

int main() {
    BitArray my_bitarr;
    init_bitarray(&my_bitarr);

    set_bit(&my_bitarr, 3);
    set_bit(&my_bitarr, 7);
    set_bit(&my_bitarr, 12);

    printf("Bit 0: %d\n", get_bit(&my_bitarr, 0));
    printf("Bit 1: %d\n", get_bit(&my_bitarr, 1));
    printf("Bit 2: %d\n", get_bit(&my_bitarr, 2));
    printf("Bit 3: %d\n", get_bit(&my_bitarr, 3));
    printf("Bit 4: %d\n", get_bit(&my_bitarr, 4));
    printf("Bit 5: %d\n", get_bit(&my_bitarr, 5));
    printf("Bit 6: %d\n", get_bit(&my_bitarr, 6));
    printf("Bit 7: %d\n", get_bit(&my_bitarr, 7));
    printf("Bit 8: %d\n", get_bit(&my_bitarr, 8));
    printf("Bit 9: %d\n", get_bit(&my_bitarr, 9));
    printf("Bit 10: %d\n", get_bit(&my_bitarr, 10));
    printf("Bit 11: %d\n", get_bit(&my_bitarr, 11));
    printf("Bit 12: %d\n", get_bit(&my_bitarr, 12));
    printf("Bit 13: %d\n", get_bit(&my_bitarr, 13));
    printf("Bit 14: %d\n", get_bit(&my_bitarr, 14));
    printf("Bit 15: %d\n", get_bit(&my_bitarr, 15));

    return 0;
}