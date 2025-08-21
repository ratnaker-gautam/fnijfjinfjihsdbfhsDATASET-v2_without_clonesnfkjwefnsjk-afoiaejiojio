//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

#define NUM_BYTES 8
#define NUM_BITS (NUM_BYTES * 8)

typedef unsigned char byte;

void print_bytes(byte* bytes, int num_bytes) {
    for (int i = 0; i < num_bytes; i++) {
        printf("%02X ", bytes[i]);
    }
    printf("\n");
}

void print_bits(byte* bytes, int num_bytes) {
    for (int i = 0; i < num_bytes; i++) {
        printf("%08b ", bytes[i]);
    }
    printf("\n");
}

int main() {
    byte bytes[NUM_BYTES] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x00, 0x11};
    int num_bytes = NUM_BYTES;

    printf("Bytes:\n");
    print_bytes(bytes, num_bytes);

    printf("Bits:\n");
    print_bits(bytes, num_bytes);

    printf("Bitwise AND:\n");
    byte result = bytes[0];
    for (int i = 1; i < num_bytes; i++) {
        result &= bytes[i];
    }
    print_bytes(&result, 1);

    printf("Bitwise OR:\n");
    result = bytes[0];
    for (int i = 1; i < num_bytes; i++) {
        result |= bytes[i];
    }
    print_bytes(&result, 1);

    printf("Bitwise XOR:\n");
    result = bytes[0];
    for (int i = 1; i < num_bytes; i++) {
        result ^= bytes[i];
    }
    print_bytes(&result, 1);

    printf("Bitwise NOT:\n");
    for (int i = 0; i < num_bytes; i++) {
        bytes[i] = ~bytes[i];
    }
    print_bytes(bytes, num_bytes);

    printf("Left Shift:\n");
    for (int i = 0; i < num_bytes; i++) {
        bytes[i] <<= 4;
    }
    print_bytes(bytes, num_bytes);

    printf("Right Shift:\n");
    for (int i = 0; i < num_bytes; i++) {
        bytes[i] >>= 4;
    }
    print_bytes(bytes, num_bytes);

    return 0;
}