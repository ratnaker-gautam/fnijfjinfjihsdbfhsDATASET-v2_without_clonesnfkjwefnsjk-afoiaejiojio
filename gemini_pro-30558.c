//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BITMAP_SIZE (1 << 20) // 1 MiB

typedef unsigned long bitmap_t;

static bitmap_t bitmap[BITMAP_SIZE / sizeof(bitmap_t)];

static bool is_prime(unsigned int n) {
    if (n < 2) {
        return false;
    }
    if (n == 2) {
        return true;
    }
    if (n % 2 == 0) {
        return false;
    }

    unsigned int i;
    for (i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            return false;
        }
    }

    return true;
}

static void set_bit(unsigned int n) {
    unsigned int index = n / (sizeof(bitmap_t) * 8);
    unsigned int bit = n % (sizeof(bitmap_t) * 8);

    bitmap[index] |= (1 << bit);
}

static bool get_bit(unsigned int n) {
    unsigned int index = n / (sizeof(bitmap_t) * 8);
    unsigned int bit = n % (sizeof(bitmap_t) * 8);

    return (bitmap[index] & (1 << bit)) != 0;
}

int main(void) {
    unsigned int n = 0;

    while (true) {
        if (is_prime(n)) {
            set_bit(n);
        }

        n += 2; // Only check odd numbers

        if (n >= BITMAP_SIZE * 8) {
            break;
        }
    }

    // Print the first 100 prime numbers
    unsigned int count = 0;
    for (n = 2; count < 100; n += 2) {
        if (get_bit(n)) {
            printf("%u\n", n);
            count++;
        }
    }

    return 0;
}