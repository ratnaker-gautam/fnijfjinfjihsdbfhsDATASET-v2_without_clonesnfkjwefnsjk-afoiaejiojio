//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: optimized
#include <stdio.h>

#define SIZE 8

void print_binary(unsigned char num) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
}

int main() {
    unsigned char num1 = 0b10101010;
    unsigned char num2 = 0b01010101;

    printf("Num1: ");
    print_binary(num1);
    printf("\n");

    printf("Num2: ");
    print_binary(num2);
    printf("\n");

    unsigned char result = num1 & num2;
    printf("AND: ");
    print_binary(result);
    printf("\n");

    result = num1 | num2;
    printf("OR: ");
    print_binary(result);
    printf("\n");

    result = num1 ^ num2;
    printf("XOR: ");
    print_binary(result);
    printf("\n");

    result = num1 << 2;
    printf("Left shift by 2: ");
    print_binary(result);
    printf("\n");

    result = num1 >> 2;
    printf("Right shift by 2: ");
    print_binary(result);
    printf("\n");

    result = ~num1;
    printf("NOT: ");
    print_binary(result);
    printf("\n");

    return 0;
}