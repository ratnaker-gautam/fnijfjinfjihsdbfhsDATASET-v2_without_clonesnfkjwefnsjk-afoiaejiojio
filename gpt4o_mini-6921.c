//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

/* Function Prototypes */
long long gcd(long long a, long long b);
long long modInverse(long long a, long long m);
long long power(long long x, unsigned long long y, unsigned long long p);
long long encrypt(long long message, long long e, long long n);
long long decrypt(long long cipher, long long d, long long n);
void generateKeys(long long *e, long long *d, long long *n);

/* Main Driver Function */
int main() {
    long long e, d, n;
    printf("Welcome to the Amazing RSA Public-Key Cryptography System!\n");
    
    /* Generate keys */
    generateKeys(&e, &d, &n);

    /* Initial message and encryption */
    long long message;
    printf("Please enter an integer message (0 - 255): ");
    scanf("%lld", &message);
    
    if (message < 0 || message > 255) {
        printf("Message must be between 0 and 255!\n");
        return -1;
    }

    long long cipher = encrypt(message, e, n);
    printf("Encrypted message: %lld\n", cipher);

    /* Decrypting the message */
    long long decryptedMessage = decrypt(cipher, d, n);
    printf("Decrypted message: %lld\n", decryptedMessage);
    
    return 0;
}

/* Function to calculate GCD */
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

/* Function to find modulo inverse */
long long modInverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x; 
    }
    return 0;
}

/* Function for modular exponentiation */
long long power(long long x, unsigned long long y, unsigned long long p) {
    long long res = 1;    
    x = x % p;           
    while (y > 0) {
        if (y & 1) 
            res = (res * x) % p; 
        y = y >> 1;     
        x = (x * x) % p; 
    }
    return res;
}

/* RSA Encryption */
long long encrypt(long long message, long long e, long long n) {
    return power(message, e, n);
}

/* RSA Decryption */
long long decrypt(long long cipher, long long d, long long n) {
    return power(cipher, d, n);
}

/* Function to generate RSA keys */
void generateKeys(long long *e, long long *d, long long *n) {
    long long p = 61; // A prime number
    long long q = 53; // Another prime number
    *n = p * q; // n = p * q
    long long phi = (p - 1) * (q - 1); // φ(n)

    /* Select an e */
    *e = 17; // Choose e
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    /* Calculate d */
    *d = modInverse(*e, phi);
    printf("Public Key: (e: %lld, n: %lld)\n", *e, *n);
    printf("Private Key: (d: %lld, n: %lld)\n", *d, *n);
}