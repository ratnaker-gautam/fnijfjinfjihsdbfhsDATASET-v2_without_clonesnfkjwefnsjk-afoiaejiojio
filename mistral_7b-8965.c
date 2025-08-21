//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_NUM 1000000
#define BUFFER_SIZE 1000

typedef struct {
    bool is_prime;
    int number;
} number_t;

number_t primes[MAX_NUM / BUFFER_SIZE + 1];

void sieve_of_eratosthenes(void) {
    int i, j, buffer_size = BUFFER_SIZE;
    for (i = 0; i < MAX_NUM / buffer_size + 1; i++) {
        primes[i].number = i * buffer_size;
        primes[i].is_prime = true;
    }

    primes[0].is_prime = false;
    primes[1].is_prime = false;

    for (i = 2; i * i <= MAX_NUM; i++) {
        if (primes[i / buffer_size].is_prime) {
            for (j = i * i; j <= MAX_NUM; j += i) {
                int index = j / buffer_size;
                primes[index].is_prime = false;
            }
        }
    }
}

int main(void) {
    clock_t start, end;
    double time_diff;

    start = clock();
    sieve_of_eratosthenes();
    end = clock();

    time_diff = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Prime numbers generated in %.10fs.\n", time_diff);

    int n, query;
    printf("Enter the number of prime numbers you want to query: ");
    scanf("%d", &n);

    printf("First %d prime numbers are:\n", n);
    for (int i = 0, count = 0; count < n; i++) {
        if (primes[i / BUFFER_SIZE].is_prime) {
            printf("%d ", primes[i].number);
            count++;
        }
    }
    printf("\n");

    printf("Enter a number to check if it's prime: ");
    scanf("%d", &query);

    int index = query / BUFFER_SIZE;
    bool is_prime = primes[index].is_prime;

    if (is_prime && query % primes[index].number == 0) {
        printf("%d is a prime number.\n", query);
    } else {
        printf("%d is not a prime number.\n", query);
    }

    return 0;
}