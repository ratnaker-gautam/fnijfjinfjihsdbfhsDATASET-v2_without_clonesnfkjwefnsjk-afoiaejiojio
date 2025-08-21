//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1024

typedef struct {
    int n;
    int e;
    int d;
} PublicKey;

typedef struct {
    int n;
    int e;
    int d;
    int p;
    int q;
} PrivateKey;

void generateKeys(PublicKey *publicKey, PrivateKey *privateKey) {
    int p, q, n, e, d;
    do {
        p = rand() % 1000;
        q = rand() % 1000;
        n = p * q;
        e = rand() % (n - 1) + 1;
        d = (e * (p - 1) + (int)pow(q, -1) * (e - 1)) % (p - 1);
    } while (gcd(d, n)!= 1);

    publicKey->n = n;
    publicKey->e = e;
    privateKey->n = n;
    privateKey->e = e;
    privateKey->d = d;
    privateKey->p = p;
    privateKey->q = q;
}

int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

int power(int base, int exponent) {
    int result = 1;
    while (exponent > 0) {
        result *= base;
        exponent--;
    }
    return result;
}

int encrypt(int message, PublicKey *publicKey) {
    return power(message, publicKey->e) % publicKey->n;
}

int decrypt(int cipher, PrivateKey *privateKey) {
    return power(cipher, privateKey->d) % privateKey->n;
}

int main() {
    PublicKey publicKey;
    PrivateKey privateKey;
    generateKeys(&publicKey, &privateKey);

    printf("Public key: (%d, %d)\n", publicKey.n, publicKey.e);
    printf("Private key: (%d, %d, %d, %d)\n", privateKey.n, privateKey.e, privateKey.d, privateKey.p);

    int message = 123;
    int cipher = encrypt(message, &publicKey);
    printf("Encrypted message: %d\n", cipher);

    int decryptedMessage = decrypt(cipher, &privateKey);
    printf("Decrypted message: %d\n", decryptedMessage);

    return 0;
}