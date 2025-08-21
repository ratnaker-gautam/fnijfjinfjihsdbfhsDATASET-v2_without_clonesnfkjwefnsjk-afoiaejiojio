//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: standalone
#include <stdio.h>

// Bitwise AND operator
void bitwise_and() {
    unsigned int a = 0x3F; // 00111111
    unsigned int b = 0x0F; // 00001111
    unsigned int result = a & b; // 00001111
    
    printf("Bitwise AND: %X\n", result);
}

// Bitwise OR operator
void bitwise_or() {
    unsigned int a = 0x3F; // 00111111
    unsigned int b = 0x0F; // 00001111
    unsigned int result = a | b; // 00111111
    
    printf("Bitwise OR: %X\n", result);
}

// Bitwise XOR operator
void bitwise_xor() {
    unsigned int a = 0x3F; // 00111111
    unsigned int b = 0x0F; // 00001111
    unsigned int result = a ^ b; // 00110100
    
    printf("Bitwise XOR: %X\n", result);
}

// Bitwise NOT operator
void bitwise_not() {
    unsigned int a = 0x3F; // 00111111
    unsigned int result = ~a; // 11000000
    
    printf("Bitwise NOT: %X\n", result);
}

// Bitwise shift left operator
void bitwise_shift_left() {
    unsigned int a = 0x3F; // 00111111
    unsigned int b = a << 2; // 11111111
    
    printf("Bitwise shift left: %X\n", b);
}

// Bitwise shift right operator
void bitwise_shift_right() {
    unsigned int a = 0x3F; // 00111111
    unsigned int b = a >> 2; // 00001111
    
    printf("Bitwise shift right: %X\n", b);
}

int main() {
    bitwise_and();
    bitwise_or();
    bitwise_xor();
    bitwise_not();
    bitwise_shift_left();
    bitwise_shift_right();
    
    return 0;
}