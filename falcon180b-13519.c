//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PRIME 10000
#define MAX_VALUE 1000

typedef struct {
    int value;
    int prime;
} prime_pair;

void generate_primes(int primes[], int num_primes) {
    int i, j;
    for (i = 2; i <= MAX_PRIME; i++) {
        prime_pair p = {i, 0};
        for (j = 0; j < num_primes; j++) {
            if (p.value % primes[j] == 0) {
                p.prime = 1;
                break;
            }
        }
        if (p.prime == 0) {
            primes[num_primes++] = i;
        }
    }
}

void generate_keys(int primes[], int num_primes, int *public_key, int *private_key) {
    int i, j, n, p, q;
    srand(time(NULL));
    n = rand() % MAX_VALUE + 1;
    p = rand() % num_primes;
    q = rand() % num_primes;
    while (gcd(p, q)!= 1) {
        p = rand() % num_primes;
        q = rand() % num_primes;
    }
    *public_key = p * q;
    *private_key = (p - 1) * (q - 1);
}

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

int encrypt(int message, int public_key, int n) {
    int result = 1;
    while (result % n!= 0) {
        result = (result * public_key) % n;
    }
    return result;
}

int decrypt(int cipher, int private_key, int n) {
    int result = 1;
    while (result % n!= 0) {
        result = (result * private_key) % n;
    }
    return result;
}

int main() {
    int primes[MAX_PRIME], num_primes = 0;
    generate_primes(primes, num_primes);

    int public_key, private_key;
    generate_keys(primes, num_primes, &public_key, &private_key);

    int message, cipher;
    printf("Enter a message: ");
    scanf("%d", &message);

    cipher = encrypt(message, public_key, MAX_VALUE);
    printf("Encrypted message: %d\n", cipher);

    int decrypted_message = decrypt(cipher, private_key, MAX_VALUE);
    printf("Decrypted message: %d\n", decrypted_message);

    return 0;
}