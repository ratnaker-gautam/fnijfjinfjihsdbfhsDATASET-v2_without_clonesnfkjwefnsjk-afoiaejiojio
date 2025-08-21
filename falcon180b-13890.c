//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

/* 
 * Bitwise operations example program
 *
 * This program demonstrates various bitwise operations in C
 * including bitwise AND, OR, XOR, left shift, right shift, 
 * bitwise NOT, and bitwise complement.
 * 
 * Author: [Your Name]
 * Date: [Date]
 */

// Define a function to print a binary representation of a number
void print_binary(int num) {
    char binary[33];
    int i = 31;
    binary[32] = '\0';
    while (num > 0) {
        binary[i--] = (num & 1) + '0';
        num >>= 1;
    }
    printf("%s\n", &binary[i + 1]);
}

int main() {
    int a = 0b1101;
    int b = 0b0011;

    // Bitwise AND
    int c = a & b;
    printf("Bitwise AND: ");
    print_binary(a);
    printf(" & ");
    print_binary(b);
    printf(" = ");
    print_binary(c);
    printf("\n");

    // Bitwise OR
    int d = a | b;
    printf("Bitwise OR: ");
    print_binary(a);
    printf(" | ");
    print_binary(b);
    printf(" = ");
    print_binary(d);
    printf("\n");

    // Bitwise XOR
    int e = a ^ b;
    printf("Bitwise XOR: ");
    print_binary(a);
    printf(" ^ ");
    print_binary(b);
    printf(" = ");
    print_binary(e);
    printf("\n");

    // Left Shift
    int f = a << 2;
    printf("Left Shift: ");
    print_binary(a);
    printf(" << 2 = ");
    print_binary(f);
    printf("\n");

    // Right Shift
    int g = a >> 2;
    printf("Right Shift: ");
    print_binary(a);
    printf(" >> 2 = ");
    print_binary(g);
    printf("\n");

    // Bitwise NOT
    int h = ~a;
    printf("Bitwise NOT: ");
    print_binary(a);
    printf(" = ");
    print_binary(h);
    printf("\n");

    // Bitwise Complement
    int i = ~a & 0xff;
    printf("Bitwise Complement: ");
    print_binary(a);
    printf(" = ");
    print_binary(i);
    printf("\n");

    return 0;
}