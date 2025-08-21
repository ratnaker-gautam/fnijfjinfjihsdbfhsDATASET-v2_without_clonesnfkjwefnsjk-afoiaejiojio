//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>

int main() {
    uint64_t a = 0x123456789abcdef0ULL;
    uint64_t b = 0xfedcba9876543210ULL;

    // Bitwise AND
    uint64_t and = a & b;
    printf("Bitwise AND: %" PRIx64 "\n", and);

    // Bitwise OR
    uint64_t or = a | b;
    printf("Bitwise OR: %" PRIx64 "\n", or);

    // Bitwise XOR
    uint64_t xor = a ^ b;
    printf("Bitwise XOR: %" PRIx64 "\n", xor);

    // Bitwise NOT
    uint64_t not = ~a;
    printf("Bitwise NOT: %" PRIx64 "\n", not);

    // Bitwise left shift
    uint64_t lshift = a << 3;
    printf("Bitwise left shift: %" PRIx64 "\n", lshift);

    // Bitwise right shift
    uint64_t rshift = a >> 3;
    printf("Bitwise right shift: %" PRIx64 "\n", rshift);

    // Bitwise rotate left
    uint64_t rotl = ((a << 3) | (a >> (64 - 3)));
    printf("Bitwise rotate left: %" PRIx64 "\n", rotl);

    // Bitwise rotate right
    uint64_t rotr = ((a >> 3) | (a << (64 - 3)));
    printf("Bitwise rotate right: %" PRIx64 "\n", rotr);

    // Bitwise swap
    uint64_t swap = ((a & 0xff00ff00ff00ff00ULL) >> 8) | ((a & 0x00ff00ff00ff00ffULL) << 8);
    printf("Bitwise swap: %" PRIx64 "\n", swap);

    // Bitwise reverse
    uint64_t reverse = 0;
    for (int i = 0; i < 64; i++) {
        reverse |= ((a >> i) & 1ULL) << (63 - i);
    }
    printf("Bitwise reverse: %" PRIx64 "\n", reverse);

    // Bitwise count set bits
    int count = 0;
    for (int i = 0; i < 64; i++) {
        count += (a >> i) & 1ULL;
    }
    printf("Bitwise count set bits: %d\n", count);

    // Bitwise check if all bits are set
    int all_set = 1;
    for (int i = 0; i < 64; i++) {
        all_set &= (a >> i) & 1ULL;
    }
    printf("Bitwise check if all bits are set: %d\n", all_set);

    // Bitwise check if any bit is set
    int any_set = 0;
    for (int i = 0; i < 64; i++) {
        any_set |= (a >> i) & 1ULL;
    }
    printf("Bitwise check if any bit is set: %d\n", any_set);

    return 0;
}