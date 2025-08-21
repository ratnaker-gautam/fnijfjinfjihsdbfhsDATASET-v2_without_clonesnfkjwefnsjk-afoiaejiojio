//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    long long n;  // Modulus for the public key and the private key
    long long e;  // Public exponent
} PublicKey;

typedef struct {
    long long n;  // Modulus for the public key and the private key
    long long d;  // Private exponent
} PrivateKey;

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long long modInverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return 1; // Should never happen
}

long long power(long long x, unsigned long long y, long long p) {
    long long res = 1; 
    x = x % p; 
    while (y > 0) {
        if (y & 1) {
            res = (res * x) % p; 
        }
        y = y >> 1; 
        x = (x * x) % p; 
    }
    return res;
}

long long isPrime(long long num) {
    if (num <= 1) return 0;
    if (num <= 3) return 1;
    if (num % 2 == 0 || num % 3 == 0) return 0;
    for (long long i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0)
            return 0;
    }
    return 1;
}

void generateKeys(PublicKey *pubKey, PrivateKey *privKey) {
    long long p, q, phi;
    
    // Generate two distinct prime numbers
    do {
        p = rand() % 100 + 50;
    } while (!isPrime(p));
    
    do {
        q = rand() % 100 + 50;
    } while (!isPrime(q) || p == q);
    
    pubKey->n = p * q;
    phi = (p - 1) * (q - 1);

    // Choose e
    do {
        pubKey->e = rand() % (phi - 2) + 2; 
    } while (gcd(pubKey->e, phi) != 1);
    
    // Calculate d
    privKey->d = modInverse(pubKey->e, phi);
    privKey->n = pubKey->n;
}

long long encrypt(PublicKey *pubKey, long long message) {
    return power(message, pubKey->e, pubKey->n);
}

long long decrypt(PrivateKey *privKey, long long cipher) {
    return power(cipher, privKey->d, privKey->n);
}

int main() {
    srand(time(0));
    
    PublicKey pubKey;
    PrivateKey privKey;
    
    generateKeys(&pubKey, &privKey);
    
    long long message;
    printf("Enter a message (numeric) to encrypt: ");
    scanf("%lld", &message);
    
    long long cipher = encrypt(&pubKey, message);
    printf("Encrypted Message: %lld\n", cipher);
    
    long long decrypted = decrypt(&privKey, cipher);
    printf("Decrypted Message: %lld\n", decrypted);
    
    printf("Public Key: (n: %lld, e: %lld)\n", pubKey.n, pubKey.e);
    printf("Private Key: (n: %lld, d: %lld)\n", privKey.n, privKey.d);
    
    return 0;
}