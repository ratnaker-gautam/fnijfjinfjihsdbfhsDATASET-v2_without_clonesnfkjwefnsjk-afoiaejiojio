//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <inttypes.h>

#define MAX_FIB_NUM  4000000

typedef struct {
    uint32_t fib_num;
    bool      is_prime;
} fib_data_t;

static fib_data_t fib_data[MAX_FIB_NUM];

static void fib_init(void)
{
    uint64_t a = 0;
    uint64_t b = 1;
    uint32_t i = 0;

    while (i < MAX_FIB_NUM) {
        fib_data[i].fib_num = (uint32_t)a;
        a += b;
        b += a;
        i++;
    }
}

static bool is_prime(uint32_t num)
{
    uint32_t i = 2;

    if (num <= 1) {
        return false;
    } else if (num <= 3) {
        return true;
    } else if (num % 2 == 0 || num % 3 == 0) {
        return false;
    }

    while (i * i <= num) {
        if (num % i == 0 || num % (i + 2) == 0) {
            return false;
        }
        i += 6;
    }

    return true;
}

static void fib_prime_init(void)
{
    uint32_t i = 0;

    while (i < MAX_FIB_NUM) {
        fib_data[i].is_prime = is_prime(fib_data[i].fib_num);
        i++;
    }
}

static void fib_print_ascii(uint32_t num)
{
    uint32_t i = 0;
    uint32_t j = 0;
    uint32_t k = 0;
    uint32_t l = 0;

    while (i < num) {
        j = 0;
        while (j < num) {
            k = 0;
            while (k < num) {
                l = 0;
                while (l < num) {
                    if (fib_data[i + j + k + l].is_prime) {
                        printf("*");
                    } else {
                        printf(" ");
                    }
                    l++;
                }
                k++;
            }
            printf("\n");
            j++;
        }
        i++;
    }
}

int main(void)
{
    fib_init();
    fib_prime_init();
    fib_print_ascii(50);

    return 0;
}