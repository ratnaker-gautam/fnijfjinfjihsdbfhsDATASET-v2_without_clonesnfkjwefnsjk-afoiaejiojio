//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Donald Knuth
#include <stdio.h>

#define N 8

int main() {
    unsigned int a = 0xAA;
    unsigned int b = 0x55;
    unsigned int c = 0x00;

    printf("Bitwise AND: ");
    for (int i = 0; i < N; i++) {
        if ((a & b) & 1) {
            c |= 1 << i;
        }
        a >>= 1;
        b >>= 1;
    }
    printf("%x\n", c);

    printf("Bitwise OR: ");
    for (int i = 0; i < N; i++) {
        if ((a | b) & 1) {
            c |= 1 << i;
        }
        a >>= 1;
        b >>= 1;
    }
    printf("%x\n", c);

    printf("Bitwise XOR: ");
    for (int i = 0; i < N; i++) {
        if ((a ^ b) & 1) {
            c |= 1 << i;
        }
        a >>= 1;
        b >>= 1;
    }
    printf("%x\n", c);

    printf("Bitwise NOT: ");
    for (int i = 0; i < N; i++) {
        if ((~a) & 1) {
            c |= 1 << i;
        }
        a >>= 1;
    }
    printf("%x\n", c);

    printf("Bitwise Left Shift: ");
    for (int i = 0; i < N; i++) {
        if ((a << 1) & 1) {
            c |= 1 << i;
        }
        a >>= 1;
    }
    printf("%x\n", c);

    printf("Bitwise Right Shift: ");
    for (int i = 0; i < N; i++) {
        if (a & 1) {
            c |= 1 << i;
        }
        a >>= 1;
    }
    printf("%x\n", c);

    return 0;
}