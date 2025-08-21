//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: accurate
#include <stdio.h>

#define SIZE 8

void show_bits(unsigned int num) {
    for (int i = SIZE - 1; i >= 0; i--) {
        if (num & (1 << i)) {
            printf("1");
        } else {
            printf("0");
        }
    }
    printf("\n");
}

int main() {
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b11010000;

    // Bitwise AND
    unsigned int result1 = num1 & num2;
    printf("Bitwise AND: ");
    show_bits(result1);

    // Bitwise OR
    unsigned int result2 = num1 | num2;
    printf("Bitwise OR: ");
    show_bits(result2);

    // Bitwise XOR
    unsigned int result3 = num1 ^ num2;
    printf("Bitwise XOR: ");
    show_bits(result3);

    // Bitwise NOT
    unsigned int result4 = ~num1;
    printf("Bitwise NOT: ");
    show_bits(result4);

    // Bit shift operations
    unsigned int result5 = num1 << 2;
    printf("Left shift by 2: ");
    show_bits(result5);

    unsigned int result6 = num1 >> 2;
    printf("Right shift by 2: ");
    show_bits(result6);

    return 0;
}