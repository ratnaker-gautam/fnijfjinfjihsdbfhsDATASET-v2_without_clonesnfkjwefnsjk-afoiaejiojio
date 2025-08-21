//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define NUM_BITS 8

int main() {
    unsigned char byte = 0b11010110;
    unsigned char mask = 0b10101010;
    unsigned char result;

    printf("Original Byte: ");
    for (int i = 0; i < NUM_BITS; i++) {
        printf("%d", (byte >> i) & 1);
    }
    printf("\n");

    result = byte & mask;
    printf("Result of AND Operation: ");
    for (int i = 0; i < NUM_BITS; i++) {
        printf("%d", (result >> i) & 1);
    }
    printf("\n");

    result = byte | mask;
    printf("Result of OR Operation: ");
    for (int i = 0; i < NUM_BITS; i++) {
        printf("%d", (result >> i) & 1);
    }
    printf("\n");

    result = byte ^ mask;
    printf("Result of XOR Operation: ");
    for (int i = 0; i < NUM_BITS; i++) {
        printf("%d", (result >> i) & 1);
    }
    printf("\n");

    result = byte << 2;
    printf("Result of Left Shift Operation: ");
    for (int i = 0; i < NUM_BITS; i++) {
        printf("%d", (result >> i) & 1);
    }
    printf("\n");

    result = byte >> 2;
    printf("Result of Right Shift Operation: ");
    for (int i = 0; i < NUM_BITS; i++) {
        printf("%d", (result >> i) & 1);
    }
    printf("\n");

    return 0;
}