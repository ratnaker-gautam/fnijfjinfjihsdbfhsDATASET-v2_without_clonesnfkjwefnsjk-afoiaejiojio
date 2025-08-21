//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: paranoid
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define PARANOID_BITWISE_SANITY_CHECK(x) ((x) != 0)

static inline uint64_t paranoid_bitwise_and(uint64_t a, uint64_t b) {
    if (!PARANOID_BITWISE_SANITY_CHECK(a)) {
        fprintf(stderr, "INVALID_ARGUMENT: a must be non-zero\n");
        abort();
    }
    if (!PARANOID_BITWISE_SANITY_CHECK(b)) {
        fprintf(stderr, "INVALID_ARGUMENT: b must be non-zero\n");
        abort();
    }
    return a & b;
}

static inline uint64_t paranoid_bitwise_or(uint64_t a, uint64_t b) {
    if (!PARANOID_BITWISE_SANITY_CHECK(a)) {
        fprintf(stderr, "INVALID_ARGUMENT: a must be non-zero\n");
        abort();
    }
    if (!PARANOID_BITWISE_SANITY_CHECK(b)) {
        fprintf(stderr, "INVALID_ARGUMENT: b must be non-zero\n");
        abort();
    }
    return a | b;
}

static inline uint64_t paranoid_bitwise_xor(uint64_t a, uint64_t b) {
    if (!PARANOID_BITWISE_SANITY_CHECK(a)) {
        fprintf(stderr, "INVALID_ARGUMENT: a must be non-zero\n");
        abort();
    }
    if (!PARANOID_BITWISE_SANITY_CHECK(b)) {
        fprintf(stderr, "INVALID_ARGUMENT: b must be non-zero\n");
        abort();
    }
    return a ^ b;
}

static inline uint64_t paranoid_bitwise_not(uint64_t a) {
    if (!PARANOID_BITWISE_SANITY_CHECK(a)) {
        fprintf(stderr, "INVALID_ARGUMENT: a must be non-zero\n");
        abort();
    }
    return ~a;
}

static inline uint64_t paranoid_bitwise_lshift(uint64_t a, uint64_t b) {
    if (!PARANOID_BITWISE_SANITY_CHECK(a)) {
        fprintf(stderr, "INVALID_ARGUMENT: a must be non-zero\n");
        abort();
    }
    if (!PARANOID_BITWISE_SANITY_CHECK(b)) {
        fprintf(stderr, "INVALID_ARGUMENT: b must be non-zero\n");
        abort();
    }
    return a << b;
}

static inline uint64_t paranoid_bitwise_rshift(uint64_t a, uint64_t b) {
    if (!PARANOID_BITWISE_SANITY_CHECK(a)) {
        fprintf(stderr, "INVALID_ARGUMENT: a must be non-zero\n");
        abort();
    }
    if (!PARANOID_BITWISE_SANITY_CHECK(b)) {
        fprintf(stderr, "INVALID_ARGUMENT: b must be non-zero\n");
        abort();
    }
    return a >> b;
}

int main() {
    uint64_t a = 0x123456789ABCDEF0;
    uint64_t b = 0xFEDCBA9876543210;

    printf("a: %016llX\n", a);
    printf("b: %016llX\n", b);

    printf("a & b: %016llX\n", paranoid_bitwise_and(a, b));
    printf("a | b: %016llX\n", paranoid_bitwise_or(a, b));
    printf("a ^ b: %016llX\n", paranoid_bitwise_xor(a, b));
    printf("~a: %016llX\n", paranoid_bitwise_not(a));
    printf("a << 4: %016llX\n", paranoid_bitwise_lshift(a, 4));
    printf("a >> 4: %016llX\n", paranoid_bitwise_rshift(a, 4));

    return 0;
}