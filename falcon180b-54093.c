//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define NUM_BITS 8
#define MAX_VALUE (1 << NUM_BITS) - 1

// Function to print binary representation of a number
void print_binary(int num) {
    for (int i = NUM_BITS - 1; i >= 0; i--) {
        printf("%d", num & (1 << i));
    }
}

int main() {
    int num1 = 0b10101010;
    int num2 = 0b01010101;

    // Bitwise AND operation
    int result1 = num1 & num2;
    printf("Bitwise AND: ");
    print_binary(num1);
    printf(" AND ");
    print_binary(num2);
    printf(" = ");
    print_binary(result1);
    printf("\n");

    // Bitwise OR operation
    int result2 = num1 | num2;
    printf("Bitwise OR: ");
    print_binary(num1);
    printf(" OR ");
    print_binary(num2);
    printf(" = ");
    print_binary(result2);
    printf("\n");

    // Bitwise XOR operation
    int result3 = num1 ^ num2;
    printf("Bitwise XOR: ");
    print_binary(num1);
    printf(" XOR ");
    print_binary(num2);
    printf(" = ");
    print_binary(result3);
    printf("\n");

    // Bitwise NOT operation
    int result4 = ~num1;
    printf("Bitwise NOT: ");
    print_binary(num1);
    printf(" NOT = ");
    print_binary(result4);
    printf("\n");

    // Bitwise shift left operation
    int result5 = num1 << 2;
    printf("Bitwise shift left by 2: ");
    print_binary(num1);
    printf(" << 2 = ");
    print_binary(result5);
    printf("\n");

    // Bitwise shift right operation
    int result6 = num1 >> 2;
    printf("Bitwise shift right by 2: ");
    print_binary(num1);
    printf(" >> 2 = ");
    print_binary(result6);
    printf("\n");

    return 0;
}