//Falcon2-11B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MODULUS 123456789
#define PRIME_1 987654321
#define PRIME_2 654321098

int main() {
    srand(time(0)); // Initialize random seed

    int p, q, n, e, d, a, b;

    // Generate random prime numbers
    do {
        p = rand() % 10000 + 1;
        q = rand() % 10000 + 1;
    } while (p == q);

    n = p * q;
    e = rand() % MODULUS;
    d = modinv(e, MODULUS); // Calculate modular inverse of e modulo MODULUS

    // Generate public key (e, n) and private key (d, n)
    printf("Public Key: (%d, %d)\n", e, n);
    printf("Private Key: (%d, %d)\n", d, n);

    return 0;
}

int modinv(int a, int m) {
    int x = 0, y = 1;

    if (m == 1) {
        return 0;
    }

    while (a > 1) {
        int t = x;
        x = y - (a / m) * x;
        y = t;
        a = a % m;
    }

    if (y < 0) {
        y += m;
    }

    return y;
}