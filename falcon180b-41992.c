//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void print_binary(int n, int num_bits) {
    for (int i = num_bits - 1; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
    }
}

int main() {
    int num1 = 0b101010;
    int num2 = 0b111100;

    printf("Binary representation of num1: ");
    print_binary(num1, 8);
    printf("\n");

    printf("Binary representation of num2: ");
    print_binary(num2, 8);
    printf("\n");

    int result = num1 & num2;
    printf("Bitwise AND of num1 and num2: ");
    print_binary(result, 8);
    printf("\n");

    result = num1 | num2;
    printf("Bitwise OR of num1 and num2: ");
    print_binary(result, 8);
    printf("\n");

    result = num1 ^ num2;
    printf("Bitwise XOR of num1 and num2: ");
    print_binary(result, 8);
    printf("\n");

    result = num1 << 2;
    printf("Bitwise left shift of num1 by 2: ");
    print_binary(result, 8);
    printf("\n");

    result = num1 >> 2;
    printf("Bitwise right shift of num1 by 2: ");
    print_binary(result, 8);
    printf("\n");

    result = ~num1;
    printf("Bitwise NOT of num1: ");
    print_binary(result, 8);
    printf("\n");

    return 0;
}