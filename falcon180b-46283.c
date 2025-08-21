//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: unmistakable
#include <stdio.h>

// Define some bitwise operators
#define AND_OPERATOR &
#define OR_OPERATOR |
#define NOT_OPERATOR ~
#define XOR_OPERATOR ^
#define LEFT_SHIFT_OPERATOR <<
#define RIGHT_SHIFT_OPERATOR >>

// Define some bitwise functions
int count_bits(int n) {
    int count = 0;
    while (n > 0) {
        if (n & 1) {
            count++;
        }
        n >>= 1;
    }
    return count;
}

int clear_bit(int n, int bit_position) {
    int mask = ~(1 << bit_position);
    return n & mask;
}

int set_bit(int n, int bit_position) {
    int mask = (1 << bit_position);
    return n | mask;
}

// Main function
int main() {
    // Example usage of bitwise operators
    int a = 10;
    int b = 5;
    int c = a & b;
    int d = a | b;
    int e = a ^ b;
    int f = a << 2;
    int g = a >> 2;
    printf("a & b = %d\n", c);
    printf("a | b = %d\n", d);
    printf("a ^ b = %d\n", e);
    printf("a << 2 = %d\n", f);
    printf("a >> 2 = %d\n", g);

    // Example usage of bitwise functions
    int h = 0b10101010;
    int i = count_bits(h);
    int j = clear_bit(h, 3);
    int k = set_bit(h, 5);
    printf("count_bits(h) = %d\n", i);
    printf("clear_bit(h, 3) = %d\n", j);
    printf("set_bit(h, 5) = %d\n", k);

    return 0;
}