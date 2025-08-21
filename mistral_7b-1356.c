//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: single-threaded
#include <stdio.h>
#include <stdint.h>

#define SIZE 10

void printBinary(uint32_t num) {
    int i;
    for (i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

int main() {
    uint32_t a = 0x12345678;
    uint32_t b = 0x9abcdef0;
    uint32_t result;

    printf("Before operation:\n");
    printBinary(a);
    printBinary(b);

    result = a & b;
    printf("After AND operation:\n");
    printBinary(result);

    result = a | b;
    printf("After OR operation:\n");
    printBinary(result);

    result = a ^ b;
    printf("After XOR operation:\n");
    printBinary(result);

    result = ~a;
    printf("After NOT operation:\n");
    printBinary(result);

    result = a << 3;
    printf("After Left Shift operation by 3:\n");
    printBinary(result);

    result = a >> 3;
    printf("After Right Shift operation by 3:\n");
    printBinary(result);

    result = a >> 3 & 0x07;
    printf("After Right Shift operation by 3 and masking with 0x07:\n");
    printBinary(result);

    return 0;
}