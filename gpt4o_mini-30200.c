//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate GCD
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

// Function to calculate modular inverse
int modInverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return -1;
}

// Function to perform modular exponentiation
long long modExp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) { // If exp is odd, multiply base with result
            result = (result * base) % mod;
        }
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod; // Square the base
    }
    return result;
}

// Function to generate keys
void generateKeys(int *e, int *d, int *n) {
    int p = 61; // A prime number
    int q = 53; // Another prime number
    *n = p * q; // Calculate n
    int phi = (p - 1) * (q - 1); // Calculate φ(n)

    // Choose e such that 1 < e < φ(n) and gcd(e, φ(n)) = 1
    for (*e = 2; *e < phi; (*e)++) {
        if (gcd(*e, phi) == 1) {
            break;
        }
    }

    *d = modInverse(*e, phi); // Calculate d
}

// Function to encrypt a message
long long encrypt(int e, int n, long long message) {
    return modExp(message, e, n);
}

// Function to decrypt a message
long long decrypt(int d, int n, long long ciphertext) {
    return modExp(ciphertext, d, n);
}

int main() {
    int e, d, n;
    generateKeys(&e, &d, &n);

    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d, n: %d)\n", d, n);

    long long message;
    printf("Enter a message to encrypt (integer): ");
    scanf("%lld", &message);

    long long ciphertext = encrypt(e, n, message);
    printf("Encrypted message: %lld\n", ciphertext);

    long long decryptedMessage = decrypt(d, n, ciphertext);
    printf("Decrypted message: %lld\n", decryptedMessage);

    return 0;
}