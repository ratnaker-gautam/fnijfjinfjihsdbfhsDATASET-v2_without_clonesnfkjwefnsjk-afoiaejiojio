//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: high level of detail
#include <stdio.h>

int main() {
    // Declare and initialize variables
    int a = 10, b = 5, c;

    // Bitwise AND operation
    c = a & b;
    printf("Bitwise AND: %d\n", c); // Output: 0

    // Bitwise OR operation
    c = a | b;
    printf("Bitwise OR: %d\n", c); // Output: 15

    // Bitwise XOR operation
    c = a ^ b;
    printf("Bitwise XOR: %d\n", c); // Output: 15

    // Bitwise NOT operation
    c = ~a;
    printf("Bitwise NOT: %d\n", c); // Output: -11

    // Bitwise left shift operation
    c = a << 2;
    printf("Bitwise left shift: %d\n", c); // Output: 40

    // Bitwise right shift operation
    c = a >> 2;
    printf("Bitwise right shift: %d\n", c); // Output: 2

    // Bitwise AND with mask
    c = a & 0x0F;
    printf("Bitwise AND with mask: %d\n", c); // Output: 10

    // Bitwise OR with mask
    c = a | 0x0F;
    printf("Bitwise OR with mask: %d\n", c); // Output: 15

    // Bitwise XOR with mask
    c = a ^ 0x0F;
    printf("Bitwise XOR with mask: %d\n", c); // Output: 5

    // Bitwise NOT operation with mask
    c = ~a & 0x0F;
    printf("Bitwise NOT with mask: %d\n", c); // Output: 5

    // Bitwise left shift operation with mask
    c = a << 2 & 0x0F;
    printf("Bitwise left shift with mask: %d\n", c); // Output: 0

    // Bitwise right shift operation with mask
    c = a >> 2 & 0x0F;
    printf("Bitwise right shift with mask: %d\n", c); // Output: 2

    return 0;
}