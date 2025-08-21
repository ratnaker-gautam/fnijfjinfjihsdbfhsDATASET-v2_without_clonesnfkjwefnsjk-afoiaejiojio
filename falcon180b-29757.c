//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PRIME 10000
#define MAX_SIZE 10000

int is_prime(int n) {
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

void generate_primes(int primes[], int size) {
    int count = 0;
    for (int i = 2; count < size; i++) {
        if (is_prime(i)) {
            primes[count++] = i;
        }
    }
}

void generate_keys(int primes[], int prime_size, int private_key[], int public_key[]) {
    srand(time(NULL));
    int p = primes[rand() % prime_size];
    int q = primes[rand() % prime_size];

    while (gcd(p, q)!= 1) {
        p = primes[rand() % prime_size];
        q = primes[rand() % prime_size];
    }

    private_key[0] = p;
    private_key[1] = q;

    public_key[0] = p * q;
    for (int i = 1; i < MAX_PRIME; i++) {
        public_key[i] = 1;
    }
}

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

int main() {
    int primes[MAX_PRIME];
    int private_key[2];
    int public_key[MAX_PRIME];

    generate_primes(primes, MAX_PRIME);
    generate_keys(primes, MAX_PRIME, private_key, public_key);

    printf("Private key: %d %d\n", private_key[0], private_key[1]);
    printf("Public key: ");
    for (int i = 0; i < MAX_PRIME; i++) {
        printf("%d ", public_key[i]);
    }
    printf("\n");

    return 0;
}