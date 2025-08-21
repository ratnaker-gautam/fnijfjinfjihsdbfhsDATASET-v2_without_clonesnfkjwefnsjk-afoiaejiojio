//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

static void display_primes(int *primes, size_t size) {
    printf("[");
    for (size_t i = 0; i < size; ++i) {
        printf("%d", primes[i]);
        if (i != size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

static bool is_prime(int num) {
    if (num <= 1) {
        return false;
    }
    for (int i = 2; i <= num / 2; ++i) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

static int *generate_primes(int limit) {
    if (limit <= 0) {
        return NULL;
    }
    size_t alloc_size = sizeof(int) * limit;
    int *primes = malloc(alloc_size);
    if (primes == NULL) {
        return NULL;
    }
    int count = 0;
    for (int i = 2; i <= limit; ++i) {
        if (is_prime(i)) {
            primes[count++] = i;
        }
    }
    return realloc(primes, sizeof(int) * count);
}

static void test_prime_generator(int limit) {
    int *primes = generate_primes(limit);
    if (primes == NULL) {
        printf("Error: Failed to allocate memory for primes.\n");
        return;
    }
    printf("Generated %zu primes up to %d:\n", ARRAY_SIZE(primes), limit);
    display_primes(primes, ARRAY_SIZE(primes));
    free(primes);
}

int main(void) {
    int tests[] = {10, 100, 1000, 10000, 100000, 1000000};
    for (size_t i = 0; i < ARRAY_SIZE(tests); ++i) {
        int limit = tests[i];
        printf("== Testing with limit %d ==\n", limit);
        test_prime_generator(limit);
        printf("\n");
    }
    printf("All tests completed successfully.\n");
    return EXIT_SUCCESS;
}