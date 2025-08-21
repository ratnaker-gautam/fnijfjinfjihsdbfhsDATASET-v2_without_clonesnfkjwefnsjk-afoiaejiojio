//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: careful
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX 1000001

bool is_prime[MAX];
char prime_sieve[MAX / 8];

void sieve_of_eratosthenes() {
    int i, j;
    memset(is_prime, true, sizeof(is_prime));
    is_prime[0] = false;
    is_prime[1] = false;

    for (i = 2; i * i <= MAX; i++) {
        if (is_prime[i]) {
            for (j = i * i; j <= MAX; j += i) {
                is_prime[j] = false;
            }
        }
    }

    int index = 0;
    for (i = 0; i < MAX; i++) {
        if (is_prime[i]) {
            prime_sieve[index++] = (char)(i + '0');
        }
    }
}

void print_primes(int n) {
    if (n < 1) {
        printf("Invalid input\n");
        return;
    }

    sieve_of_eratosthenes();

    int i = 0;
    while (prime_sieve[i] != '\0') {
        int prime = prime_sieve[i] - '0';
        if (prime > n) {
            break;
        }
        printf("%d ", prime);
        i++;
    }

    printf("\n");
}

bool is_c_prime(int n) {
    if (n < 2) {
        return false;
    }

    int sum = 0;
    for (int i = 0; n > 0; i++) {
        int rem = n % 10;
        sum += rem * rem;
        n /= 10;
    }

    return is_prime[sum];
}

int main() {
    int n;
    scanf("%d", &n);

    clock_t start = clock();
    print_primes(n);

    int count = 0;
    for (int i = 2; i <= n; i++) {
        if (is_c_prime(i)) {
            printf("%d ", i);
            count++;
        }
    }
    printf("\nNumber of C primes <= %d: %d\n", n, count);

    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", time_taken);

    return 0;
}