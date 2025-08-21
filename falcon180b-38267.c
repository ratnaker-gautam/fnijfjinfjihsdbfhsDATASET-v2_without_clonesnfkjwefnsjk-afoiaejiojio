//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: ephemeral
#include <stdio.h>
#include <stdint.h>

#define N 8

void print_binary(uint8_t num) {
    for (int i = 0; i < N; i++) {
        printf("%d", (num >> i) & 1);
    }
}

int main() {
    uint8_t num1 = 0b11110000;
    uint8_t num2 = 0b00001111;

    printf("Binary representation of num1: ");
    print_binary(num1);
    printf("\n");

    printf("Binary representation of num2: ");
    print_binary(num2);
    printf("\n");

    uint8_t result = num1 & num2;
    printf("Bitwise AND of num1 and num2: ");
    print_binary(result);
    printf("\n");

    result = num1 | num2;
    printf("Bitwise OR of num1 and num2: ");
    print_binary(result);
    printf("\n");

    result = num1 ^ num2;
    printf("Bitwise XOR of num1 and num2: ");
    print_binary(result);
    printf("\n");

    result = num1 << 2;
    printf("Left shift of num1 by 2: ");
    print_binary(result);
    printf("\n");

    result = num1 >> 2;
    printf("Right shift of num1 by 2: ");
    print_binary(result);
    printf("\n");

    result = ~num1;
    printf("Bitwise NOT of num1: ");
    print_binary(result);
    printf("\n");

    return 0;
}