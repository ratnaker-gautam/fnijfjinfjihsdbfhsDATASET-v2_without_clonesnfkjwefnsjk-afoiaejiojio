//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX 1024

// Function prototypes
int gcd(int a, int b);
int modInverse(int a, int m);
long long power(long long x, unsigned int y, unsigned int p);
int isPrime(int num);
void generateKeys(int* e, int* d, int* n);
void encryptDecryptMessage(char* message, int key, int n, char* result, int mode);

int main() {
    int p, q, n, e, d;
    char message[MAX], encrypted[MAX], decrypted[MAX];

    // Step 1: Generate keys
    generateKeys(&e, &d, &n);
    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d)\n", d);
    
    // Step 2: Input message for encryption
    printf("Enter a message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline character

    // Step 3: Encrypt the message
    encryptDecryptMessage(message, e, n, encrypted, 1);
    printf("Encrypted message: %s\n", encrypted);
    
    // Step 4: Decrypt the message
    encryptDecryptMessage(encrypted, d, n, decrypted, 0);
    printf("Decrypted message: %s\n", decrypted);

    return 0;
}

// Function to calculate GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to find modular inverse
int modInverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++) {
        if ( (a * x) % m == 1)
            return x;
    }
    return -1; // If inverse doesn't exist
}

// Function to perform modular exponentiation
long long power(long long x, unsigned int y, unsigned int p) {
    long long res = 1;
    x = x % p; // Update x if it is more than or equal to p
    while (y > 0) {
        // If y is odd, multiply x with result
        if (y & 1)
            res = (res * x) % p;
        // y must be even now
        y = y >> 1; // y = y/2
        x = (x * x) % p; // Change x to x^2
    }
    return res;
}

// Function to check if a number is prime
int isPrime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

// Function to generate public and private keys
void generateKeys(int* e, int* d, int* n) {
    int p, q;

    // Get two distinct prime numbers
    do {
        p = rand() % 50 + 1; // Random number from 1 to 50
    } while (!isPrime(p));
    
    do {
        q = rand() % 50 + 1; // Random number from 1 to 50
    } while (!isPrime(q) || q == p);

    *n = p * q; // n is the product of p and q
    int phi = (p - 1) * (q - 1); // φ(n)

    // Choosing e
    do {
        *e = rand() % (phi - 1) + 1; // Generate random e
    } while (gcd(*e, phi) != 1); // Ensure gcd(e, φ(n)) = 1

    // Calculate d
    *d = modInverse(*e, phi);
}

// Function to encrypt/decrypt the message
void encryptDecryptMessage(char* message, int key, int n, char* result, int mode) {
    char temp[MAX] = {0};
    int len = strlen(message);
    
    for (int i = 0; i < len; i++) {
        temp[i] = (char) power(message[i], key, n);
    }
    strcpy(result, temp);
}