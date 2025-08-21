//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function to calculate the greatest common divisor (GCD)
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function to calculate the modular inverse
int modInverse(int e, int phi) {
    e = e % phi;
    for (int x = 1; x < phi; x++) {
        if ((e * x) % phi == 1) {
            return x;
        }
    }
    return 1; // Return -1 for error during modular inverse calculation
}

// Function to perform modular exponentiation
long long modPow(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) { // If exp is odd, multiply with base
            result = (result * base) % mod;
        }
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod; // Square the base
    }
    return result;
}

// Function to find a prime number greater than or equal to n
int nextPrime(int n) {
    int i, j, isPrime;
    for (i = n; ; i++) {
        isPrime = 1;
        for (j = 2; j <= sqrt(i); j++) {
            if (i % j == 0) {
                isPrime = 0;
                break;
            }
        }
        if (isPrime) return i;
    }
}

// Generate RSA keys
void generateKeys(int *n, int *e, int *d) {
    int p = nextPrime(61); // Get next prime
    int q = nextPrime(53); // Get next prime
    *n = p * q; // n = p * q
    int phi = (p - 1) * (q - 1); // φ(n) = (p-1)(q-1)

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    *e = 3; // Smallest prime number greater than 1
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Calculate d, the mod inverse of e
    *d = modInverse(*e, phi);
}

// Encrypt using public key
long long encrypt(int n, int e, long long message) {
    return modPow(message, e, n);
}

// Decrypt using private key
long long decrypt(int n, int d, long long cipher) {
    return modPow(cipher, d, n);
}

int main() {
    int n, e, d;
    generateKeys(&n, &e, &d); // Generate keys

    printf("Public Key: (n = %d, e = %d)\n", n, e);
    printf("Private Key: (d = %d)\n", d);

    long long message = 123; // Example message
    printf("Original Message: %lld\n", message);

    // Encrypt the message
    long long cipher = encrypt(n, e, message);
    printf("Encrypted Message: %lld\n", cipher);

    // Decrypt the message
    long long decryptedMessage = decrypt(n, d, cipher);
    printf("Decrypted Message: %lld\n", decryptedMessage);

    return 0;
}