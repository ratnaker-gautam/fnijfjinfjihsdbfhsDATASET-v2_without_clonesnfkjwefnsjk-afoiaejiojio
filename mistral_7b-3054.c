//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_SIZE 100

typedef struct {
    uint8_t data[MAX_SIZE];
    size_t size;
} my_bitset_t;

void my_bitset_init(my_bitset_t *bs) {
    memset(bs->data, 0, MAX_SIZE);
    bs->size = 0;
}

size_t my_bitset_size(my_bitset_t *bs) {
    return (bs->size + 7) / 8;
}

void my_bitset_set(my_bitset_t *bs, size_t index) {
    size_t byte_index = index / 8;
    size_t bit_index = index % 8;
    bs->data[byte_index] |= (1 << bit_index);
}

int my_bitset_get(const my_bitset_t *bs, size_t index) {
    size_t byte_index = index / 8;
    size_t bit_index = index % 8;
    return (bs->data[byte_index] & (1 << bit_index)) != 0;
}

int main(void) {
    my_bitset_t bitset;
    my_bitset_init(&bitset);

    size_t i;
    for (i = 0; i < 128; i++) {
        size_t index = i % MAX_SIZE;
        if (index < bitset.size) {
            my_bitset_set(&bitset, index);
        }
    }

    for (i = 0; i < bitset.size; i++) {
        if (my_bitset_get(&bitset, i)) {
            printf("Bit %lu is set\n", i);
        }
    }

    return EXIT_SUCCESS;
}