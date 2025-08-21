//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define a Notion of Love
typedef struct {
    int p; // Prime number (private)
    int q; // Another prime (private)
    int n; // n = p * q (public)
    int e; // Public exponent
    int d; // Private exponent
} LoveTokens;

// Function to find GCD
int gcd(int a, int b) {
    return (b == 0) ? a : gcd(b, a % b);
}

// Function to calculate modular inverse using Extended Euclidean Algorithm
int modInverse(int a, int m) {
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // If no mod inverse exists
}

// Function to generate Love Tokens
LoveTokens generateLoveTokens(int p, int q) {
    LoveTokens tokens;
    tokens.p = p;
    tokens.q = q;
    tokens.n = p * q;
    
    tokens.e = 3; // Selecting a small prime for e
    while (gcd(tokens.e, (p-1)*(q-1)) != 1) {
        tokens.e++;
    }

    tokens.d = modInverse(tokens.e, (p-1)*(q-1));

    return tokens;
}

// Function to encrypt a message
long long encrypt(int message, int e, int n) {
    long long cipher = 1;
    for (int i = 0; i < e; i++) {
        cipher = (cipher * message) % n;
    }
    return cipher;
}

// Function to decrypt a message
long long decrypt(long long cipher, int d, int n) {
    long long message = 1;
    for (int i = 0; i < d; i++) {
        message = (message * cipher) % n;
    }
    return message;
}

int main() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two star-crossed lovers, oh what fate they glean.\n");
    
    // Declare two prime numbers (our love tokens)
    int p = 61; // Romeo's secret
    int q = 53; // Juliet's secret
    
    // Generate Love Tokens
    LoveTokens tokens = generateLoveTokens(p, q);
    
    printf("Alas! Romeo and Juliet engage in silent encryptions...\n");
    printf("Their secret LoveTokens: (n: %d, e: %d, d: %d)\n", tokens.n, tokens.e, tokens.d);
    
    // The message of love (numerical code)
    int message = 1234; // A message from Romeo to Juliet
    printf("Romeo sends his love's message: %d\n", message);
    
    // Encrypt the message
    long long cipher = encrypt(message, tokens.e, tokens.n);
    printf("Juliet receives the ciphered love: %lld\n", cipher);
    
    // Decrypt the message
    long long decryptedMessage = decrypt(cipher, tokens.d, tokens.n);
    printf("With a curious heart, she reveals: %lld\n", decryptedMessage);
    
    // Conclusion
    if (decryptedMessage == message) {
        printf("Their love, unbroken by the trials of encryption!\n");
    } else {
        printf("Alas! A foul curse befalls their hearts...\n");
    }

    printf("Their story echoes through the ages,\n");
    printf("Like whispers of love on eternal pages.\n");
    
    return 0;
}