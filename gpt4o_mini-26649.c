//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function to compute GCD of two numbers
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to find modular inverse using Extended Euclidean Algorithm
long long modInverse(long long a, long long m) {
    long long m0 = m;
    long long y = 0, x = 1;

    if (m == 1) return 0;

    while (a > 1) {
        long long q = a / m;
        long long t = m;

        m = a % m;
        a = t;
        t = y;

        y = x - q * y;
        x = t;
    }

    if (x < 0) x += m0;

    return x;
}

// Function to perform modular exponentiation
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

// Function to generate RSA keys
void generateKeys(long long *n, long long *e, long long *d) {
    long long p = 61;    // First prime number
    long long q = 53;    // Second prime number
    *n = p * q; 
    long long phi = (p - 1) * (q - 1);
    
    *e = 17;  // Choose e
      
    // Ensure e and phi are coprime
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }
    
    // Calculate d, the modular inverse of e modulo phi
    *d = modInverse(*e, phi);
}

// Function to encrypt a message
long long encrypt(long long plaintext, long long e, long long n) {
    return power(plaintext, e, n);
}

// Function to decrypt a message
long long decrypt(long long ciphertext, long long d, long long n) {
    return power(ciphertext, d, n);
}

int main() {
    long long n, e, d;
    generateKeys(&n, &e, &d);

    char message[256]; // Initialize message
    printf("Enter a message as a number (0-9): ");
    fgets(message, sizeof(message), stdin);
    long long plaintext = atol(message);

    long long ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted message: %lld\n", ciphertext);

    long long decryptedMessage = decrypt(ciphertext, d, n);
    printf("Decrypted message: %lld\n", decryptedMessage);

    // Verify if original message equals decrypted message
    if (plaintext == decryptedMessage) {
        printf("Success: The original message matches the decrypted message.\n");
    } else {
        printf("Error: The decrypted message does not match the original message.\n");
    }

    return 0;
}