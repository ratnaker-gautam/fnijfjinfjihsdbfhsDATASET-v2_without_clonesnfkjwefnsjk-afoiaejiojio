//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: invasive
#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <stdlib.h>

#define INVASIVE_BITWISE 1

typedef struct {
    uint32_t flags;
    int value;
} my_int;

#if INVASIVE_BITWISE

void set_bit(my_int *number, uint32_t bit) {
    number->flags |= 1 << bit;
}

void unset_bit(my_int *number, uint32_t bit) {
    number->flags &= ~(1 << bit);
}

int get_bit(const my_int *number, uint32_t bit) {
    return (number->flags >> bit & 1) != 0;
}

void toggle_bit(my_int *number, uint32_t bit) {
    number->flags ^= 1 << bit;
}

void print_flags(const my_int *number) {
    printf("Flags: 0x%08x\n", number->flags);
}

#else

#define set_bit(number, bit) ((number)->value |= (1 << (bit)))
#define unset_bit(number, bit) ((number)->value &= ~(1 << (bit)))
#define get_bit(number, bit) ((number)->value >> (bit) & 1)
#define toggle_bit(number, bit) ((number)->value ^= (1 << (bit)))
#define print_flags(number) printf("Value: %d\n", (number)->value)

#endif

int main() {
    my_int x;
    x.value = 1234;

    set_bit(&x, 0);
    set_bit(&x, 1);
    set_bit(&x, 2);
    set_bit(&x, 3);

    print_flags(&x);

    unset_bit(&x, 1);

    print_flags(&x);

    toggle_bit(&x, 3);

    print_flags(&x);

    if (get_bit(&x, 1)) {
        printf("Bit 1 is set!\n");
    } else {
        printf("Bit 1 is not set.\n");
    }

    if (get_bit(&x, 4)) {
        printf("Bit 4 is set!\n");
    } else {
        printf("Bit 4 is not set.\n");
    }

    return 0;
}