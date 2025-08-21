//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define NUM_BITS 8
#define NUM_BYTES 2

void print_binary(unsigned char byte) {
    for (int i = 0; i < NUM_BITS; i++) {
        printf("%d", (byte >> i) & 1);
    }
}

void print_bytes(unsigned char* bytes, int num_bytes) {
    for (int i = 0; i < num_bytes; i++) {
        printf("%.2hhx ", bytes[i]);
    }
    printf("\n");
}

int main() {
    unsigned char bytes[NUM_BYTES];

    bytes[0] = 0b11010110;
    bytes[1] = 0b01101001;

    printf("Bytes: ");
    print_bytes(bytes, NUM_BYTES);

    printf("Bitwise OR: ");
    unsigned char result = bytes[0] | bytes[1];
    print_binary(result);

    printf("Bitwise AND: ");
    result = bytes[0] & bytes[1];
    print_binary(result);

    printf("Bitwise XOR: ");
    result = bytes[0] ^ bytes[1];
    print_binary(result);

    printf("Bitwise NOT: ");
    result = ~bytes[0];
    print_binary(result);

    printf("Left Shift: ");
    result = bytes[0] << 2;
    print_binary(result);

    printf("Right Shift: ");
    result = bytes[0] >> 2;
    print_binary(result);

    return 0;
}