//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: portable
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define MAX 1000000

bool is_prime(unsigned int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    unsigned int sqrt_n = sqrt(n) + 1;
    for (unsigned int i = 3; i <= sqrt_n; i += 2) {
        if (n % i == 0)
            return false;
    }

    return true;
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    unsigned int primes[MAX];
    unsigned int count = 0;

    printf("First %d prime numbers:\n", MAX);

    unsigned int n = 2;
    while (count < MAX) {
        if (is_prime(n)) {
            primes[count++] = n;
            if (count < MAX)
                printf("%d ", n);
        }
        n++;
    }

    printf("\n");

    unsigned int target = rand() % MAX + 1;
    printf("Searching for a prime number close to %d...\n", target);

    unsigned int left = 0;
    unsigned int right = target;

    while (left < right) {
        unsigned int mid = (left + right) / 2;

        if (is_prime(mid)) {
            if (abs(mid - target) < 100) {
                printf("Found a prime number close to %d: %d\n", target, mid);
                break;
            }
            left = mid;
        } else {
            right = mid;
        }
    }

    return 0;
}