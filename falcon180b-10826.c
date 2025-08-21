//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_PRIMES 10000

int is_prime(int num);
void generate_primes(int count);

int main() {
    srand(time(NULL));

    // Generate random number
    int random_num = rand() % MAX_NUM + 1;

    printf("Elementary, my dear Watson! We've generated a random number: %d\n", random_num);

    // Generate prime numbers up to the given count
    int prime_count = rand() % MAX_PRIMES + 1;
    printf("Now, let's find %d prime numbers...\n", prime_count);
    generate_primes(prime_count);

    return 0;
}

int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }

    for (int i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }

    return 1;
}

void generate_primes(int count) {
    int primes[MAX_PRIMES];
    int index = 0;

    printf("Searching for prime numbers...\n");

    for (int i = 2; index < count; i++) {
        if (is_prime(i)) {
            primes[index] = i;
            index++;
        }
    }

    if (index == count) {
        printf("Found %d prime numbers!\n", count);
    } else {
        printf("Only found %d prime numbers...\n", index);
    }

    for (int i = 0; i < index; i++) {
        printf("%d ", primes[i]);
    }

    printf("\n");
}