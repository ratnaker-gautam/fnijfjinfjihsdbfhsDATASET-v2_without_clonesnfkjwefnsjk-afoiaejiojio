//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate GCD
long long gcd(long long a, long long b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to compute the modular inverse using Extended Euclidean Algorithm
long long modInverse(long long a, long long m) {
    long long m0 = m, t, q;
    long long x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        // q is quotient
        q = a / m;
        t = m;

        // m is remainder now, process same as Euclid's algorithm
        m = a % m, a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    // Make x1 positive
    if (x1 < 0)
        x1 += m0;

    return x1;
}

// Function to calculate (base^exp) % mod using Exponentiation by Squaring
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1)  // If exp is odd
            result = (result * base) % mod;

        exp = exp >> 1;   // Divide exp by 2
        base = (base * base) % mod; // Square the base
    }
    
    return result;
}

// Function to check if a number is prime
int isPrime(long long n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;

    if (n % 2 == 0 || n % 3 == 0) return 0;

    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;
    }
    return 1;
}

// Helper function to generate large prime numbers for RSA
long long generateLargePrime() {
    long long prime;
    do {
        prime = rand() % 1000 + 1000; // Generate a number between 1000 and 2000
    } while (!isPrime(prime));
    return prime;
}

// Function to generate RSA keys
void generateKeys(long long *publicKey, long long *privateKey, long long *n) {
    long long p = generateLargePrime();
    long long q = generateLargePrime();
    *n = p * q;

    long long phi = (p - 1) * (q - 1);

    // Choose e
    long long e = 3;
    while (gcd(e, phi) != 1) {
        e += 2; // Ensure e is odd
    }

    *publicKey = e;
    *privateKey = modInverse(e, phi);
}

// Function to encrypt the message
long long encrypt(long long message, long long publicKey, long long n) {
    return power(message, publicKey, n);
}

// Function to decrypt the message
long long decrypt(long long cipherText, long long privateKey, long long n) {
    return power(cipherText, privateKey, n);
}

int main() {
    long long publicKey, privateKey, n;
    generateKeys(&publicKey, &privateKey, &n);

    printf("Public Key: (e: %lld, n: %lld)\n", publicKey, n);
    printf("Private Key: %lld\n", privateKey);

    long long message;

    printf("Enter a message to encrypt (as a number): ");
    scanf("%lld", &message);

    long long cipherText = encrypt(message, publicKey, n);
    printf("Encrypted message: %lld\n", cipherText);

    long long decryptedMessage = decrypt(cipherText, privateKey, n);
    printf("Decrypted message: %lld\n", decryptedMessage);

    return 0;
}