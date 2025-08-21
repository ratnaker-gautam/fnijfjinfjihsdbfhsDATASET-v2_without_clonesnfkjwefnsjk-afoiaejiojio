//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 1024

// Function to generate random prime number
int isPrime(int n) {
    if (n <= 1)
        return 0;
    for (int i = 2; i <= n / 2; i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

void generateKeys() {
    int p, q, n, phi;

    // Generate two random prime numbers p and q
    do {
        p = rand() % 10000 + 1;
        q = rand() % 10000 + 1;
    } while (!isPrime(p) ||!isPrime(q));

    n = p * q;
    phi = (p - 1) * (q - 1);

    // Choose a random number e such that 1 < e < phi and e is co-prime to phi
    int e = rand() % phi + 1;
    while (gcd(e, phi)!= 1) {
        e = rand() % phi + 1;
    }

    printf("Public key: (%d, %d)\n", e, n);
    printf("Private key: (%d, %d)\n", e, phi);
}

int gcd(int a, int b) {
    if (a == 0)
        return b;
    return gcd(b % a, a);
}

int main() {
    generateKeys();
    return 0;
}