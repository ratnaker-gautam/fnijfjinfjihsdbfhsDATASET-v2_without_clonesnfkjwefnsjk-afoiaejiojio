//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct prime_number_generator {
    unsigned int current_prime;
    unsigned int next_prime;
    unsigned int *primes;
    unsigned int primes_count;
    unsigned int primes_capacity;
} prime_number_generator;

prime_number_generator *create_prime_number_generator(void) {
    prime_number_generator *generator = malloc(sizeof(prime_number_generator));
    if (generator == NULL) {
        return NULL;
    }

    generator->current_prime = 0;
    generator->next_prime = 2;
    generator->primes = NULL;
    generator->primes_count = 0;
    generator->primes_capacity = 0;

    return generator;
}

void destroy_prime_number_generator(prime_number_generator *generator) {
    if (generator->primes != NULL) {
        free(generator->primes);
    }

    free(generator);
}

bool is_prime(unsigned int number) {
    if (number <= 1) {
        return false;
    }

    for (unsigned int i = 2; i * i <= number; i++) {
        if (number % i == 0) {
            return false;
        }
    }

    return true;
}

unsigned int get_next_prime(prime_number_generator *generator) {
    if (generator->current_prime == generator->next_prime) {
        generator->current_prime = generator->next_prime;

        if (generator->primes_count == generator->primes_capacity) {
            generator->primes_capacity = generator->primes_capacity * 2 + 1;
            generator->primes = realloc(generator->primes, generator->primes_capacity * sizeof(unsigned int));
        }

        do {
            generator->next_prime++;
        } while (!is_prime(generator->next_prime));

        generator->primes[generator->primes_count++] = generator->next_prime;
    }

    return generator->current_prime;
}

int main(void) {
    prime_number_generator *generator = create_prime_number_generator();
    if (generator == NULL) {
        perror("Failed to create prime number generator");
        return EXIT_FAILURE;
    }

    for (unsigned int i = 0; i < 100; i++) {
        printf("%u\n", get_next_prime(generator));
    }

    destroy_prime_number_generator(generator);

    return EXIT_SUCCESS;
}