//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: dynamic
#include <stdio.h>

int main() {
    int a = 0b10101010;
    int b = 0b10101101;
    int c = 0b10101010;
    int d = 0b10101101;

    // Bitwise AND
    printf("Bitwise AND: %d\n", a & b);

    // Bitwise OR
    printf("Bitwise OR: %d\n", a | b);

    // Bitwise XOR
    printf("Bitwise XOR: %d\n", a ^ b);

    // Bitwise NOT
    printf("Bitwise NOT: %d\n", ~a);

    // Left Shift
    printf("Left Shift: %d\n", a << 2);

    // Right Shift
    printf("Right Shift: %d\n", a >> 2);

    // Bitwise AND with a mask
    printf("Bitwise AND with mask: %d\n", (a & 0b11010100) >> 2);

    // Bitwise OR with a mask
    printf("Bitwise OR with mask: %d\n", (a | 0b11010100) >> 2);

    // Bitwise XOR with a mask
    printf("Bitwise XOR with mask: %d\n", (a ^ 0b11010100) >> 2);

    // Bitwise NOT with a mask
    printf("Bitwise NOT with mask: %d\n", ~(a & 0b11010100) >> 2);

    // Bit manipulation to swap two variables
    a = a ^ b;
    b = a ^ b;
    a = a ^ b;
    printf("Swapped variables: %d %d\n", a, b);

    // Bitwise AND to check if a number is even
    int num = 10;
    if (num & 1) {
        printf("%d is odd\n", num);
    } else {
        printf("%d is even\n", num);
    }

    // Bitwise OR to check if a number is odd
    if (num | 1) {
        printf("%d is odd\n", num);
    } else {
        printf("%d is even\n", num);
    }

    // Bitwise XOR to swap two variables without using a third variable
    a = a ^ b;
    b = a ^ b;
    a = a ^ b;
    printf("Swapped variables without a third variable: %d %d\n", a, b);

    return 0;
}