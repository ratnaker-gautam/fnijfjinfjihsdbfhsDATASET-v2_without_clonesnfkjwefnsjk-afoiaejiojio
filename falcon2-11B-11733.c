//Falcon2-11B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PRIMES 100
#define MAX_EXPONENTS 10
#define MAX_BITS 1024

int isPrime(int n) {
    if (n == 1) {
        return 0;
    }
    if (n == 2) {
        return 1;
    }
    if (n % 2 == 0) {
        return 0;
    }
    for (int i = 3; i <= sqrt(n); i += 2) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));

    int primes[MAX_PRIMES];
    int exponents[MAX_EXPONENTS];
    int n, e;

    for (int i = 0; i < MAX_PRIMES; i++) {
        primes[i] = rand() % 1000 + 1;
    }

    for (int i = 0; i < MAX_EXPONENTS; i++) {
        exponents[i] = rand() % 100 + 1;
    }

    for (int i = 0; i < MAX_PRIMES; i++) {
        for (int j = i + 1; j < MAX_PRIMES; j++) {
            n = primes[i] * primes[j];
            if (isPrime(n)) {
                break;
            }
        }
        if (isPrime(n)) {
            break;
        }
    }

    for (int i = 0; i < MAX_EXPONENTS; i++) {
        for (int j = i + 1; j < MAX_EXPONENTS; j++) {
            e = exponents[i] * exponents[j];
            if (isPrime(e)) {
                break;
            }
        }
        if (isPrime(e)) {
            break;
        }
    }

    printf("n = %d\ne = %d\n", n, e);

    char message[] = "Hello, world!";
    int len = strlen(message);
    int ciphertext[len];
    int i;

    for (i = 0; i < len; i++) {
        ciphertext[i] = message[i] ^ (e % (1 << 8));
    }

    printf("Ciphertext: %s\n", ciphertext);

    char decrypted[len];
    for (i = 0; i < len; i++) {
        decrypted[i] = (ciphertext[i] ^ n % (1 << 8)) ^ exponents[0];
    }

    printf("Decrypted message: %s\n", decrypted);

    return 0;
}