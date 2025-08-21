//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: decentralized
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SIZE 10
#define BIT_MASK 0x01

typedef struct {
    uint8_t data[MAX_SIZE];
    size_t length;
} Bitvector;

void bitvector_init(Bitvector *bitvector) {
    memset(bitvector->data, 0, MAX_SIZE);
    bitvector->length = 0;
}

bool bitvector_get(const Bitvector *bitvector, size_t index) {
    if (index >= bitvector->length) {
        return false;
    }

    return (bitvector->data[index / 8] & (BIT_MASK << (index % 8))) != 0;
}

void bitvector_set(Bitvector *bitvector, size_t index, bool value) {
    if (index >= bitvector->length) {
        bitvector->length = index + 1;
        if (bitvector->length > MAX_SIZE) {
            fprintf(stderr, "Bitvector overflow\n");
            return;
        }
    }

    if (value) {
        bitvector->data[index / 8] |= BIT_MASK << (index % 8);
    } else {
        bitvector->data[index / 8] &= ~(BIT_MASK << (index % 8));
    }
}

void print_bitvector(const Bitvector *bitvector) {
    for (size_t i = 0; i < bitvector->length; ++i) {
        printf("%d ", bitvector_get(bitvector, i));
    }
    printf("\n");
}

void xor_bitvectors(const Bitvector *a, const Bitvector *b, Bitvector *result) {
    if (a->length != b->length) {
        fprintf(stderr, "Bitvectors have different lengths\n");
        return;
    }

    result->length = a->length;

    for (size_t i = 0; i < result->length; ++i) {
        bool a_bit = bitvector_get(a, i);
        bool b_bit = bitvector_get(b, i);

        bitvector_set(result, i, a_bit ^ b_bit);
    }
}

int main(int argc, char *argv[]) {
    Bitvector a, b, result;

    bitvector_init(&a);
    bitvector_init(&b);

    for (size_t i = 0; i < MAX_SIZE / 2; ++i) {
        bitvector_set(&a, i, true);
    }

    for (size_t i = MAX_SIZE / 2; i < MAX_SIZE; ++i) {
        bitvector_set(&b, i, true);
    }

    xor_bitvectors(&a, &b, &result);

    printf("Bitvector A: ");
    print_bitvector(&a);

    printf("Bitvector B: ");
    print_bitvector(&b);

    printf("Bitvector A XOR Bitvector B: ");
    print_bitvector(&result);

    return 0;
}