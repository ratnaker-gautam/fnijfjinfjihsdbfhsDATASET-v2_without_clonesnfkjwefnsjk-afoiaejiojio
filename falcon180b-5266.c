//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_BITS 8

typedef enum {
    BIT_0 = 1 << 0,
    BIT_1 = 1 << 1,
    BIT_2 = 1 << 2,
    BIT_3 = 1 << 3,
    BIT_4 = 1 << 4,
    BIT_5 = 1 << 5,
    BIT_6 = 1 << 6,
    BIT_7 = 1 << 7
} Bit;

void print_bits(int num) {
    int i;
    for (i = 0; i < NUM_BITS; i++) {
        if (num & (1 << i)) {
            printf("1");
        } else {
            printf("0");
        }
    }
}

int main() {
    int num1 = 0b10101010;
    int num2 = 0b01010101;

    printf("Num1: ");
    print_bits(num1);
    printf("\n");

    printf("Num2: ");
    print_bits(num2);
    printf("\n");

    printf("Num1 OR Num2: ");
    int result = num1 | num2;
    print_bits(result);
    printf("\n");

    printf("Num1 AND Num2: ");
    result = num1 & num2;
    print_bits(result);
    printf("\n");

    printf("Num1 XOR Num2: ");
    result = num1 ^ num2;
    print_bits(result);
    printf("\n");

    printf("Num1 NOT: ");
    result = ~num1;
    print_bits(result);
    printf("\n");

    printf("Num1 shift left by 2: ");
    result = num1 << 2;
    print_bits(result);
    printf("\n");

    printf("Num1 shift right by 2: ");
    result = num1 >> 2;
    print_bits(result);
    printf("\n");

    return 0;
}