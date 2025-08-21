//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000
#define PRIME 31

int isPrime(int n);
void generateKeys(int *publicKey, int *privateKey);
int encrypt(int plainText, int publicKey);
int decrypt(int cipherText, int privateKey);

int main() {
    int plainText, cipherText, publicKey, privateKey;

    // Generate public and private keys
    generateKeys(&publicKey, &privateKey);

    // Encrypt the plaintext
    plainText = 123456;
    cipherText = encrypt(plainText, publicKey);

    // Decrypt the ciphertext
    plainText = decrypt(cipherText, privateKey);

    printf("Plaintext: %d\n", plainText);
    return 0;
}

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

void generateKeys(int *publicKey, int *privateKey) {
    int n, e, d;

    // Choose two large prime numbers
    do {
        n = rand() % MAX_SIZE + 1;
    } while (!isPrime(n));

    do {
        e = rand() % (PRIME - 1) + 2;
    } while (!isPrime(e));

    // Calculate the private key
    d = (int)pow(e, -1) % (PRIME - 1);

    *publicKey = e;
    *privateKey = d;
}

int encrypt(int plainText, int publicKey) {
    return (int)pow(plainText, publicKey) % MAX_SIZE;
}

int decrypt(int cipherText, int privateKey) {
    return (int)pow(cipherText, privateKey) % MAX_SIZE;
}