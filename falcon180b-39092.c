//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to generate random prime number
int is_prime(int num) {
    int i;
    for (i = 2; i <= num/2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    // Set the number of bits for the key
    int bits = 1024;

    // Generate two large prime numbers
    int p = 0, q = 0;
    while (!is_prime(p)) {
        p = rand() % (bits/2) + 1;
    }
    while (!is_prime(q)) {
        q = rand() % (bits/2) + 1;
    }

    // Calculate n = p * q
    int n = p * q;

    // Calculate totient function (phi)
    int phi = (p-1) * (q-1);

    // Choose a number e such that 1 < e < phi and e is coprime to phi
    int e = 0;
    while (1 < e && e < phi && gcd(e, phi)!= 1) {
        e = rand() % phi;
    }

    // Calculate d such that d * e = 1 mod phi
    int d = 0;
    while (1 < e && e < phi && gcd(d, phi)!= 1) {
        d = rand() % phi;
    }

    // Public key = (n, e)
    printf("Public key: (%d, %d)\n", n, e);

    // Private key = (n, d)
    printf("Private key: (%d, %d)\n", n, d);

    return 0;
}

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}