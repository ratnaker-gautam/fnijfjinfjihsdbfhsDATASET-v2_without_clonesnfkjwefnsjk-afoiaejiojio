//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    int e;      // public exponent
    int n;      // modulus
} PublicKey;

typedef struct {
    int d;      // private exponent
    int n;      // modulus
} PrivateKey;

int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

int modInverse(int e, int phi) {
    for (int x = 1; x < phi; x++) {
        if ((e * x) % phi == 1)
            return x;
    }
    return 0; // if not found
}

int isPrime(int num) {
    if (num <= 1)
        return 0;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

int generatePrime() {
    int num;
    do {
        num = rand() % 100 + 2; // random number between 2 and 101
    } while (!isPrime(num));
    return num;
}

int calculatePhi(int p, int q) {
    return (p - 1) * (q - 1);
}

PublicKey generatePublicKey(int e, int n) {
    PublicKey pubKey = {e, n};
    return pubKey;
}

PrivateKey generatePrivateKey(int d, int n) {
    PrivateKey privKey = {d, n};
    return privKey;
}

void generateKeys(PublicKey* pubKey, PrivateKey* privKey) {
    int p = generatePrime();
    int q = generatePrime();
    int n = p * q;
    int phi = calculatePhi(p, q);
    int e = 3; // Choosing a small prime for simplicity

    while (gcd(e, phi) != 1) {
        e += 2;
    }

    int d = modInverse(e, phi);

    *pubKey = generatePublicKey(e, n);
    *privKey = generatePrivateKey(d, n);

    printf("Generated primes: p = %d, q = %d\n", p, q);
    printf("Public Key: (e = %d, n = %d)\n", pubKey->e, pubKey->n);
    printf("Private Key: (d = %d, n = %d)\n", privKey->d, privKey->n);
}

int encrypt(int message, PublicKey pubKey) {
    return (int) fmod(pow(message, pubKey.e), pubKey.n);
}

int decrypt(int cipherText, PrivateKey privKey) {
    return (int) fmod(pow(cipherText, privKey.d), privKey.n);
}

int main() {
    srand(time(0));

    PublicKey pubKey;
    PrivateKey privKey;
    
    generateKeys(&pubKey, &privKey);

    int message;
    printf("Enter a message (integer between 0 and %d): ", pubKey.n - 1);
    scanf("%d", &message);

    if (message < 0 || message >= pubKey.n) {
        printf("Invalid message! Must be between 0 and %d\n", pubKey.n - 1);
        return 1;
    }

    int cipherText = encrypt(message, pubKey);
    printf("Encrypted message: %d\n", cipherText);

    int decryptedMessage = decrypt(cipherText, privKey);
    printf("Decrypted message: %d\n", decryptedMessage);

    return 0;
}