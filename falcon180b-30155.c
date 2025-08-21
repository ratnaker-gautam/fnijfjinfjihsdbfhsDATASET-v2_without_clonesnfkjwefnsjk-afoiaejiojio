//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define BIT_SET(x, y) ((x) | (1 << (y)))
#define BIT_CLEAR(x, y) ((x) & ~(1 << (y)))
#define BIT_TOGGLE(x, y) ((x) ^ (1 << (y)))
#define BIT_CHECK(x, y) ((x) & (1 << (y)))

#define NUM_BITS 8

int main() {
    unsigned char data = 0b10101010;
    unsigned char mask = 0b11110000;
    int i;

    printf("Data: %02X\n", data);

    for (i = 0; i < NUM_BITS; i++) {
        if (BIT_CHECK(data, i)) {
            printf("Bit %d is set.\n", i);
        } else {
            printf("Bit %d is clear.\n", i);
        }
    }

    printf("\n");

    printf("Setting bit 4...\n");
    data = BIT_SET(data, 4);
    printf("Data: %02X\n", data);

    printf("\n");

    printf("Clearing bit 2...\n");
    data = BIT_CLEAR(data, 2);
    printf("Data: %02X\n", data);

    printf("\n");

    printf("Toggling bit 7...\n");
    data = BIT_TOGGLE(data, 7);
    printf("Data: %02X\n", data);

    printf("\n");

    printf("Checking bit 3...\n");
    if (BIT_CHECK(data, 3)) {
        printf("Bit 3 is set.\n");
    } else {
        printf("Bit 3 is clear.\n");
    }

    return 0;
}