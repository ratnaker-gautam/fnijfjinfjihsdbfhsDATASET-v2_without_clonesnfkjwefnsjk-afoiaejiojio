//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: innovative
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#define MAX 1000001

void sieve_of_eratosthenes_with_a_twist(int limit) {
    bool is_prime[limit];
    int primes[100];
    int prime_count = 0;

    memset(is_prime, true, sizeof(is_prime));

    // Handle edge case: 0 and 1 are not prime numbers
    is_prime[0] = is_prime[1] = false;

    for (int p = 2; p * p < limit; ++p) {
        if (is_prime[p]) {
            for (int i = p * p; i < limit; i += p)
                is_prime[i] = false;

            if (prime_count < 100)
                primes[prime_count++] = p;
        }
    }

    printf("First 100 prime numbers:\n");
    for (int i = 0; i < prime_count; ++i)
        printf("%d ", primes[i]);
    printf("\n");

    // Check if sqrt(MAX) is an integer to find the limit of our prime search
    if (sqrt(MAX) == (int)sqrt(MAX)) {
        is_prime[(int)sqrt(MAX)] = false;
        int last_prime = 0;
        for (int n = MAX; n >= 2; --n) {
            if (is_prime[n]) {
                last_prime = n;
                break;
            }
        }

        printf("The last prime number below %d is %d.\n", MAX, last_prime);
    }
}

int main() {
    const double PI = 3.14159265358979323846;

    // Generate prime numbers up to the limit calculated from pi
    int limit = (int)(PI * PI + PI);
    printf("The prime number generator has been activated.\n");
    sieve_of_eratosthenes_with_a_twist(limit);

    return 0;
}