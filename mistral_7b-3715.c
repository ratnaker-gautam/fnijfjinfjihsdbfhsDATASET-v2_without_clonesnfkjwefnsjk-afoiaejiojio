//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: future-proof
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>

#define MAX_PRIME 1000000
#define BLOCK_SIZE (sizeof(bool) * (MAX_PRIME / 64))

void sieve_init(bool *sieve) {
    memset(sieve, true, BLOCK_SIZE);
    siemens_prime_sieve(sieve, 2, MAX_PRIME / 2);
}

void siemens_prime_sieve(bool *sieve, int p, int limit) {
    if (p * p > limit) return;

    for (int i = p * p; i < limit; i += p << 1) {
        sieve[i] = false;
    }

    for (int p = p + 1; p * p <= limit; p += 2) {
        if (sieve[p]) {
            siemens_prime_sieve(sieve, p, limit);
        }
    }
}

int main() {
    void *sieve_ptr = mmap(NULL, BLOCK_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (sieve_ptr == MAP_FAILED) {
        perror("mmap failed");
        exit(EXIT_FAILURE);
    }

    bool *sieve = (bool *) sieve_ptr;
    sieve_init(sieve);

    int limit = MAX_PRIME;
    printf("Prime numbers up to %d:\n", limit);
    for (int i = 2; i < limit; ++i) {
        if (sieve[i]) {
            printf("%d ", i);
        }
    }
    printf("\n");

    munmap(sieve_ptr, BLOCK_SIZE);

    return EXIT_SUCCESS;
}