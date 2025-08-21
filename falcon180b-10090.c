//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PRIME 1000000007
#define MAX 1000000
#define MOD (PRIME - 1)

int isPrime(int n) {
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

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

int modInverse(int a, int n) {
    int x, y, d;
    if (a == 0) {
        return 0;
    }
    d = gcd(a, n);
    if (d == 1) {
        return 1;
    }
    x = modInverse(d, n);
    y = (a - 1) / d * x;
    return (y % n + n) % n;
}

void generateKeys() {
    int e, d;
    srand(time(NULL));
    do {
        e = rand() % (MAX - 1) + 2;
    } while (!isPrime(e));
    d = modInverse(e, MOD);
    printf("Public key: %d %d\n", e, d);
    printf("Private key: %d %d\n", d, e);
}

int main() {
    generateKeys();
    return 0;
}