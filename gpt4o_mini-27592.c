//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to calculate GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to find modular inverse using Extended Euclidean Algorithm
int modInverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return 1; // Should not happen in valid RSA
}

// Function to generate a random prime number
int isPrime(int num) {
    if (num <= 1) return 0;
    if (num <= 3) return 1;

    if (num % 2 == 0 || num % 3 == 0) return 0;

    for (int i = 5; i * i <= num; i += 6)
        if (num % i == 0 || num % (i + 2) == 0)
            return 0;

    return 1;
}

int generateRandomPrime(int min, int max) {
    int prime;
    do {
        prime = min + rand() % (max - min);
    } while (!isPrime(prime));
    return prime;
}

// Function to generate RSA Keys
void generateRSAKeys(int *n, int *e, int *d, int p, int q) {
    *n = p * q; // n = p * q
    int phi = (p - 1) * (q - 1); // φ(n) = (p-1)(q-1)

    // Choose e such that 1 < e < φ(n) and gcd(e, φ(n)) = 1
    *e = 2; 
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }
    
    // Calculate d, the modular inverse of e mod φ(n)
    *d = modInverse(*e, phi);
}

// Function to encrypt the message
int encrypt(int message, int e, int n) {
    int cipher = 1;
    for (int i = 0; i < e; i++) {
        cipher = (cipher * message) % n;
    }
    return cipher;
}

// Function to decrypt the message
int decrypt(int cipher, int d, int n) {
    int message = 1;
    for (int i = 0; i < d; i++) {
        message = (message * cipher) % n;
    }
    return message;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Configure parameters
    int p = generateRandomPrime(50, 100); // 1st prime number
    int q = generateRandomPrime(50, 100); // 2nd prime number
    int n, e, d;

    printf("Generated primes: p = %d, q = %d\n", p, q);
    
    // Generate RSA keys
    generateRSAKeys(&n, &e, &d, p, q);
    
    printf("Public Key (e, n): (%d, %d)\n", e, n);
    printf("Private Key (d, n): (%d, %d)\n", d, n);

    // Enter the message to encrypt
    printf("Enter a number to encrypt (0 to %d): ", n-1);
    int message;
    scanf("%d", &message);
    
    if (message < 0 || message >= n) {
        printf("Message out of range!\n");
        return 1;
    }

    // Encrypt the message
    int cipher = encrypt(message, e, n);
    printf("Encrypted message: %d\n", cipher);
    
    // Decrypt the message
    int decrypted_message = decrypt(cipher, d, n);
    printf("Decrypted message: %d\n", decrypted_message);

    return 0;
}