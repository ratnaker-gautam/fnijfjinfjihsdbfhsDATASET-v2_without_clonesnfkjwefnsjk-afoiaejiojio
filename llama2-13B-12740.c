//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: accurate
#include <stdio.h>

int main() {
    int a, b, c, d, e;
    int result;

    // Bitwise AND operation
    a = 0b11010101;
    b = 0b11101001;
    c = a & b;
    printf("Bitwise AND of 0x%x and 0x%x: 0x%x\n", a, b, c);

    // Bitwise OR operation
    a = 0b11010101;
    b = 0b11101001;
    c = a | b;
    printf("Bitwise OR of 0x%x and 0x%x: 0x%x\n", a, b, c);

    // Bitwise XOR operation
    a = 0b11010101;
    b = 0b11101001;
    c = a ^ b;
    printf("Bitwise XOR of 0x%x and 0x%x: 0x%x\n", a, b, c);

    // Bitwise NOT operation
    a = 0b11010101;
    c = ~a;
    printf("Bitwise NOT of 0x%x: 0x%x\n", a, c);

    // Bitshift left operation
    a = 0b11010101;
    b = 1;
    c = a << b;
    printf("Bitshift left of 0x%x by %d: 0x%x\n", a, b, c);

    // Bitshift right operation
    a = 0b11010101;
    b = 1;
    c = a >> b;
    printf("Bitshift right of 0x%x by %d: 0x%x\n", a, b, c);

    // Bitwise AND with mask operation
    a = 0b11010101;
    b = 0b11100000;
    c = a & b;
    printf("Bitwise AND of 0x%x with mask 0x%x: 0x%x\n", a, b, c);

    // Bitwise OR with mask operation
    a = 0b11010101;
    b = 0b11100000;
    c = a | b;
    printf("Bitwise OR of 0x%x with mask 0x%x: 0x%x\n", a, b, c);

    // Bitwise XOR with mask operation
    a = 0b11010101;
    b = 0b11100000;
    c = a ^ b;
    printf("Bitwise XOR of 0x%x with mask 0x%x: 0x%x\n", a, b, c);

    return 0;
}