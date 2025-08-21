//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_BITS 8
#define NUM_BYTES 1

void print_binary(int num) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
}

int main() {
    int num1 = 0b11011000;
    int num2 = 0b00101100;
    int num3 = 0b10101010;
    int num4 = 0b11110000;
    int num5 = 0b00000111;

    printf("Binary representation of num1: ");
    print_binary(num1);
    printf("\n");

    printf("Binary representation of num2: ");
    print_binary(num2);
    printf("\n");

    printf("Binary representation of num3: ");
    print_binary(num3);
    printf("\n");

    printf("Binary representation of num4: ");
    print_binary(num4);
    printf("\n");

    printf("Binary representation of num5: ");
    print_binary(num5);
    printf("\n");

    printf("Bitwise OR of num1 and num2: ");
    printf("%d\n", num1 | num2);

    printf("Bitwise XOR of num1 and num2: ");
    printf("%d\n", num1 ^ num2);

    printf("Bitwise AND of num1 and num2: ");
    printf("%d\n", num1 & num2);

    printf("Bitwise NOT of num1: ");
    printf("%d\n", ~num1);

    printf("Bitwise left shift of num1 by 2: ");
    printf("%d\n", num1 << 2);

    printf("Bitwise right shift of num1 by 2: ");
    printf("%d\n", num1 >> 2);

    return 0;
}