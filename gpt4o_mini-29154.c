//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    long e; // public exponent
    long n; // modulus
} PublicKey;

typedef struct {
    long d; // private exponent
    long n; // modulus
} PrivateKey;

// Function prototypes
long gcd(long a, long b);
long modInverse(long a, long m);
long power(long x, long y, long p);
long encrypt(long message, PublicKey pubKey);
long decrypt(long cipherText, PrivateKey privKey);
void generateKeys(PublicKey *pubKey, PrivateKey *privKey);

int main() {
    PublicKey pubKey;
    PrivateKey privKey;
    long message, cipherText;

    srand(time(0));

    generateKeys(&pubKey, &privKey);

    printf("Public Key: (e = %ld, n = %ld)\n", pubKey.e, pubKey.n);
    printf("Private Key: (d = %ld, n = %ld)\n", privKey.d, privKey.n);

    printf("Enter a message to encrypt (numeric only): ");
    scanf("%ld", &message);

    cipherText = encrypt(message, pubKey);
    printf("Encrypted Message: %ld\n", cipherText);

    long decryptedMessage = decrypt(cipherText, privKey);
    printf("Decrypted Message: %ld\n", decryptedMessage);

    return 0;
}

void generateKeys(PublicKey *pubKey, PrivateKey *privKey) {
    long p = 61; // prime number 1
    long q = 53; // prime number 2
    long n = p * q; // modulus
    long phi = (p - 1) * (q - 1); // Euler's totient function

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    long e = 3; // Small prime number
    while (gcd(e, phi) != 1) {
        e += 2; // Try next odd number
    }

    long d = modInverse(e, phi);

    pubKey->e = e;
    pubKey->n = n;
    privKey->d = d;
    privKey->n = n;
}

long gcd(long a, long b) {
    return b == 0 ? a : gcd(b, a % b);
}

long modInverse(long a, long m) {
    long m0 = m, t, q;
    long x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        // q is quotient
        q = a / m;
        t = m;

        // m is remainder now, process same as Euclid's algorithm
        m = a % m;
        a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    // Make x1 positive
    if (x1 < 0)
        x1 += m0;

    return x1;
}

long power(long x, long y, long p) {
    long res = 1; // Initialize result

    x = x % p; // Update x if it is more than or equal to p

    if (x == 0) return 0; // In case x is divisible by p

    while (y > 0) {
        // If y is odd, multiply x with result
        if (y & 1)
            res = (res * x) % p;

        // y must be even now
        y = y >> 1; // y = y / 2
        x = (x * x) % p; // Change x to x^2
    }
    return res;
}

long encrypt(long message, PublicKey pubKey) {
    return power(message, pubKey.e, pubKey.n);
}

long decrypt(long cipherText, PrivateKey privKey) {
    return power(cipherText, privKey.d, privKey.n);
}