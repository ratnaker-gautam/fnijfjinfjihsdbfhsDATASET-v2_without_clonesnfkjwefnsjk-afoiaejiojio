//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: unmistakable
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 1000000
#define BUFFER_SIZE 100

typedef struct {
    int number;
    bool is_prime;
} number_status;

void sieve_of_eratosthenes(number_status *numbers) {
    int limit = sqrt(MAX);

    memset(numbers, 0, sizeof(number_status) * (MAX + 1));

    numbers[0].number = 0;
    numbers[0].is_prime = false;

    numbers[1].number = 1;
    numbers[1].is_prime = false;

    for (int i = 2; i <= limit; i++) {
        if (numbers[i].is_prime) {
            for (int j = i * i; j <= MAX; j += i) {
                numbers[j].is_prime = false;
            }
        }
    }
}

void print_primes(number_status *numbers) {
    int count = 0;

    for (int i = 0; i <= MAX; i++) {
        if (numbers[i].is_prime) {
            printf("%d ", numbers[i].number);
            count++;

            if (count % BUFFER_SIZE == 0) {
                printf("\n");
            }
        }
    }

    printf("\nNumber of prime numbers found: %d\n", count);
}

int main() {
    srand(time(NULL));

    number_status *numbers = malloc(sizeof(number_status) * (MAX + 1));

    sieve_of_eratosthenes(numbers);
    print_primes(numbers);

    free(numbers);

    return 0;
}