//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>

#define MAX_BITS 64

struct binary_number {
    uint64_t value;
    int num_bits;
};

struct binary_number create_binary_number(uint64_t value, int num_bits) {
    struct binary_number bn;
    bn.value = value;
    bn.num_bits = num_bits;
    return bn;
}

void print_binary_number(struct binary_number bn) {
    for (int i = bn.num_bits - 1; i >= 0; i--) {
        printf("%" PRIu64, (bn.value >> i) & 1);
    }
    printf("\n");
}

struct binary_number add_binary_numbers(struct binary_number bn1, struct binary_number bn2) {
    uint64_t sum = bn1.value + bn2.value;
    int num_bits = bn1.num_bits > bn2.num_bits ? bn1.num_bits : bn2.num_bits;

    struct binary_number result = create_binary_number(sum, num_bits);

    for (int i = num_bits - 1; i >= 0; i--) {
        if (((result.value >> i) & 1) == 1) {
            if (i - 1 >= 0 && ((result.value >> (i - 1)) & 1) == 1) {
                result.value &= ~(1ULL << i);
                result.value &= ~(1ULL << (i - 1));
                result.value |= (1ULL << (i - 2));
            }
        }
    }

    return result;
}

struct binary_number subtract_binary_numbers(struct binary_number bn1, struct binary_number bn2) {
    uint64_t difference = bn1.value - bn2.value;
    int num_bits = bn1.num_bits > bn2.num_bits ? bn1.num_bits : bn2.num_bits;

    struct binary_number result = create_binary_number(difference, num_bits);

    for (int i = num_bits - 1; i >= 0; i--) {
        if (((result.value >> i) & 1) == 0) {
            if (i - 1 >= 0 && ((result.value >> (i - 1)) & 1) == 0) {
                result.value |= (1ULL << i);
                result.value |= (1ULL << (i - 1));
                result.value &= ~(1ULL << (i - 2));
            }
        }
    }

    return result;
}

struct binary_number multiply_binary_numbers(struct binary_number bn1, struct binary_number bn2) {
    uint64_t product = bn1.value * bn2.value;
    int num_bits = bn1.num_bits + bn2.num_bits;

    struct binary_number result = create_binary_number(product, num_bits);

    return result;
}

struct binary_number divide_binary_numbers(struct binary_number bn1, struct binary_number bn2) {
    uint64_t quotient = bn1.value / bn2.value;
    int num_bits = bn1.num_bits - bn2.num_bits;

    struct binary_number result = create_binary_number(quotient, num_bits);

    return result;
}

int main() {
    struct binary_number bn1 = create_binary_number(0b10101010101010101010101010101010, 64);
    struct binary_number bn2 = create_binary_number(0b11111111111111111111111111111111, 64);

    printf("bn1: ");
    print_binary_number(bn1);

    printf("bn2: ");
    print_binary_number(bn2);

    printf("bn1 + bn2: ");
    struct binary_number sum = add_binary_numbers(bn1, bn2);
    print_binary_number(sum);

    printf("bn1 - bn2: ");
    struct binary_number difference = subtract_binary_numbers(bn1, bn2);
    print_binary_number(difference);

    printf("bn1 * bn2: ");
    struct binary_number product = multiply_binary_numbers(bn1, bn2);
    print_binary_number(product);

    printf("bn1 / bn2: ");
    struct binary_number quotient = divide_binary_numbers(bn1, bn2);
    print_binary_number(quotient);

    return 0;
}