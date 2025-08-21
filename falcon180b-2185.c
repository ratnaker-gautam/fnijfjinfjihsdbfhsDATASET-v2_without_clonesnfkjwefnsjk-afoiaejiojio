//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_PRIMES 10000
#define MAX_PRIME_SIZE 100

typedef struct {
    int value;
    int is_prime;
} Prime;

Prime primes[MAX_NUM_PRIMES];
int num_primes;

void generate_primes() {
    srand(time(NULL));
    num_primes = 0;

    for (int i = 2; i <= MAX_PRIME_SIZE; i++) {
        if (is_prime(i)) {
            primes[num_primes].value = i;
            primes[num_primes].is_prime = 1;
            num_primes++;
        }
    }
}

int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }

    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }

    return 1;
}

void generate_keys() {
    int p, q;
    do {
        p = rand() % MAX_PRIME_SIZE + 2;
        q = rand() % MAX_PRIME_SIZE + 2;
    } while (gcd(p, q)!= 1);

    int n = p * q;
    int phi_n = (p - 1) * (q - 1);

    int e = rand() % phi_n + 1;
    while (gcd(e, phi_n)!= 1) {
        e = rand() % phi_n + 1;
    }

    int d = extended_euclid(e, phi_n);

    printf("Public key: (%d, %d)\n", e, n);
    printf("Private key: (%d, %d)\n", d, n);
}

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }

    return gcd(b, a % b);
}

int extended_euclid(int a, int b) {
    if (b == 0) {
        return 1;
    }

    int x, y;
    int gcd_result = extended_euclid(b, a % b);
    x = gcd_result;
    y = (a - b * gcd_result) / b;

    return x;
}

int main() {
    generate_primes();
    generate_keys();

    return 0;
}