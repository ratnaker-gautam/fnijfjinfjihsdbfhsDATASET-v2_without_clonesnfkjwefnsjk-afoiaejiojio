//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: random
#include <stdio.h>

int main() {
    int num1 = 0x1F;
    int num2 = 0x07;
    int res;

    // AND operation
    res = num1 & num2;
    printf("AND operation: %d & %d = %d\n", num1, num2, res);

    // OR operation
    res = num1 | num2;
    printf("OR operation: %d | %d = %d\n", num1, num2, res);

    // XOR operation
    res = num1 ^ num2;
    printf("XOR operation: %d ^ %d = %d\n", num1, num2, res);

    // Left shift operation
    res = num1 << 2;
    printf("Left shift operation: %d << 2 = %d\n", num1, res);

    // Right shift operation
    res = num1 >> 2;
    printf("Right shift operation: %d >> 2 = %d\n", num1, res);

    // Bitwise NOT operation
    res = ~num1;
    printf("Bitwise NOT operation: ~%d = %d\n", num1, res);

    // Bitwise AND NOT operation
    res = num1 & ~num2;
    printf("Bitwise AND NOT operation: %d & ~%d = %d\n", num1, num2, res);

    // Bitwise OR NOT operation
    res = num1 | ~num2;
    printf("Bitwise OR NOT operation: %d | ~%d = %d\n", num1, num2, res);

    // Bitwise XOR NOT operation
    res = num1 ^ ~num2;
    printf("Bitwise XOR NOT operation: %d ^ ~%d = %d\n", num1, num2, res);

    // Bitwise NOT AND operation
    res = ~(num1 & num2);
    printf("Bitwise NOT AND operation: ~(%d & %d) = %d\n", num1, num2, res);

    // Bitwise NOT OR operation
    res = ~(num1 | num2);
    printf("Bitwise NOT OR operation: ~(%d | %d) = %d\n", num1, num2, res);

    // Bitwise NOT XOR operation
    res = ~(num1 ^ num2);
    printf("Bitwise NOT XOR operation: ~(%d ^ %d) = %d\n", num1, num2, res);

    return 0;
}