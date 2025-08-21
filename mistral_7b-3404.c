//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: Donald Knuth
#include <stdio.h>
#include <stdint.h>

typedef uint32_t word_t;

void print_bits(word_t x) {
    int i;
    for (i = 31; i >= 0; --i) {
        putchar(i >= (int)(x & 1) ? '1' : '0');
        if (i % 7 == 0 && i != 0) putchar(' ');
    }
    putchar('\n');
}

void reverse_bits(word_t* x) {
    int i;
    word_t tmp;

    for (i = 0; i < 32; ++i) {
        tmp = *x >> i & 1;
        *x = *x << (32 - i - 1) | tmp << i;
    }
}

int main() {
    word_t x, y, z;

    x = 0x5a5a5a5a;
    y = 0x6b6b6b6b;
    z = 0;

    print_bits(x);
    reverse_bits(&x);
    print_bits(x);

    z = x & y;
    print_bits(z);

    x |= y;
    print_bits(x);

    x ^= y;
    print_bits(x);

    x &= ~y;
    print_bits(x);

    x ^= y;
    x &= y;
    print_bits(x);

    return 0;
}