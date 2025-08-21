//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: creative
#include <stdio.h>
#include <stdint.h>

#define SWAP(x, y) do { uint32_t temp = (x) ^ ((y) & ~(x)); (x) = (y) ^ ((x) & ~(y)); (y) = temp; } while (0)

typedef uint32_t myint_t;

void print_bits(myint_t value) {
    int i;
    for (i = 31; i >= 0; i--) {
        printf("%d", (value >> i) & 1);
    }
    printf("\n");
}

int main() {
    myint_t a = 0x5A5A5A5A, b = 0x55555555, c;
    printf("Before:\n");
    print_bits(a);
    print_bits(b);

    c = a & ~b;
    printf("a & ~b = ");
    print_bits(c);

    c = a | b;
    printf("a | b = ");
    print_bits(c);

    c = a ^ b;
    printf("a ^ b = ");
    print_bits(c);

    c = a << 1;
    printf("a << 1 = ");
    print_bits(c);

    c = a >> 1;
    printf("a >> 1 = ");
    print_bits(c);

    c = ~a;
    printf("~a = ");
    print_bits(c);

    SWAP(a, b);
    printf("After swapping a and b:\n");
    print_bits(a);
    print_bits(b);

    return 0;
}