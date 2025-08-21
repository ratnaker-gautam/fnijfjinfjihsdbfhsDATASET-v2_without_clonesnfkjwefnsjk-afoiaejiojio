//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to compute GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to find modular exponentiation
int modExp(int base, int exp, int mod) {
    int result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        exp = exp >> 1; // exp = exp / 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate a random prime number in a given range
int isPrime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

int generateRandomPrime(int min, int max) {
    int prime;
    do {
        prime = rand() % (max - min + 1) + min;
    } while (!isPrime(prime));
    return prime;
}

// Function to generate RSA keys
void generateKeys(int *e, int *d, int *n) {
    int p = generateRandomPrime(61, 89); // First prime
    int q = generateRandomPrime(61, 89); // Second prime
    *n = p * q;
    int phi = (p - 1) * (q - 1);

    // Choose e
    *e = 3; // Simple choice for demonstration
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Compute d
    for (int k = 1; k < phi; k++) {
        if ((k * phi + 1) % (*e) == 0) {
            *d = (k * phi + 1) / (*e);
            break;
        }
    }
}

// Function to encrypt the message
int encrypt(int message, int e, int n) {
    return modExp(message, e, n);
}

// Function to decrypt the message
int decrypt(int cipher, int d, int n) {
    return modExp(cipher, d, n);
}

int main() {
    srand(time(0)); // Seed for randomness
    
    int e, d, n;
    generateKeys(&e, &d, &n);
    
    printf("Public Key: (e=%d, n=%d)\n", e, n);
    printf("Private Key: (d=%d)\n", d);

    int message;
    printf("Enter a message (Integer): ");
    scanf("%d", &message);

    int cipher = encrypt(message, e, n);
    printf("Encrypted Message: %d\n", cipher);

    int decryptedMessage = decrypt(cipher, d, n);
    printf("Decrypted Message: %d\n", decryptedMessage);
    
    return 0;
}