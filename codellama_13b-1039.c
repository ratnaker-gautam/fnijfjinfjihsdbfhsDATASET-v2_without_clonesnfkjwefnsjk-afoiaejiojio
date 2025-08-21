//Code Llama-13B DATASET v1.0 Category: Bitwise operations ; Style: creative
// Bitwise Operations Example Program

#include <stdio.h>

int main() {
    // Declare variables
    int a, b, c, d, e, f, g, h, i, j, k, l;

    // Initialize variables
    a = 1;
    b = 2;
    c = 3;
    d = 4;
    e = 5;
    f = 6;
    g = 7;
    h = 8;
    i = 9;
    j = 10;
    k = 11;
    l = 12;

    // Perform bitwise operations
    printf("Bitwise AND: %d\n", a & b);
    printf("Bitwise OR: %d\n", a | b);
    printf("Bitwise XOR: %d\n", a ^ b);
    printf("Bitwise NOT: %d\n", ~a);
    printf("Bitwise Left Shift: %d\n", a << 1);
    printf("Bitwise Right Shift: %d\n", a >> 1);

    // Perform bitwise operations with multiple variables
    printf("Bitwise AND with multiple variables: %d\n", (a & b) & (c & d));
    printf("Bitwise OR with multiple variables: %d\n", (a | b) | (c | d));
    printf("Bitwise XOR with multiple variables: %d\n", (a ^ b) ^ (c ^ d));
    printf("Bitwise NOT with multiple variables: %d\n", ~(a & b & c & d));

    // Perform bitwise operations with negative numbers
    printf("Bitwise AND with negative numbers: %d\n", (a & b) & (c & -d));
    printf("Bitwise OR with negative numbers: %d\n", (a | b) | (c | -d));
    printf("Bitwise XOR with negative numbers: %d\n", (a ^ b) ^ (c ^ -d));
    printf("Bitwise NOT with negative numbers: %d\n", ~(a & b & c & -d));

    // Perform bitwise operations with negative numbers and multiple variables
    printf("Bitwise AND with negative numbers and multiple variables: %d\n", (a & b) & (c & d) & (e & -f));
    printf("Bitwise OR with negative numbers and multiple variables: %d\n", (a | b) | (c | d) | (e | -f));
    printf("Bitwise XOR with negative numbers and multiple variables: %d\n", (a ^ b) ^ (c ^ d) ^ (e ^ -f));
    printf("Bitwise NOT with negative numbers and multiple variables: %d\n", ~(a & b & c & d & e & -f));

    return 0;
}