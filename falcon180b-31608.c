//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Donald Knuth
#include <stdio.h>

// Bitwise operations
void bitwise_and(int a, int b) {
    printf("Bitwise AND: %d\n", a & b);
}

void bitwise_or(int a, int b) {
    printf("Bitwise OR: %d\n", a | b);
}

void bitwise_xor(int a, int b) {
    printf("Bitwise XOR: %d\n", a ^ b);
}

void bitwise_not(int a) {
    printf("Bitwise NOT: %d\n", ~a);
}

void bitwise_left_shift(int a, int b) {
    printf("Bitwise left shift by %d: %d\n", b, a << b);
}

void bitwise_right_shift(int a, int b) {
    printf("Bitwise right shift by %d: %d\n", b, a >> b);
}

int main() {
    int a = 10, b = 7;

    // Bitwise AND
    bitwise_and(a, b);

    // Bitwise OR
    bitwise_or(a, b);

    // Bitwise XOR
    bitwise_xor(a, b);

    // Bitwise NOT
    bitwise_not(a);

    // Bitwise left shift
    bitwise_left_shift(a, 2);

    // Bitwise right shift
    bitwise_right_shift(a, 2);

    return 0;
}