//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Structure to hold RSA keys
typedef struct {
    long long n; // modulus
    long long e; // public exponent
    long long d; // private exponent
} RSAKey;

// Function to compute gcd
long long gcd(long long a, long long b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to compute modular inverse
long long modInverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return 1;
}

// Function to perform modular exponentiation
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        exp = exp >> 1; // divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate prime numbers
int isPrime(long long num) {
    if (num <= 1)
        return 0;
    for (long long i = 2; i <= sqrt(num); i++) {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

// Function to generate RSA keys
RSAKey generateRSAKeys() {
    srand(time(NULL));
    long long p, q;
    do {
        p = rand() % 100 + 50; // random prime candidate
    } while (!isPrime(p));
    
    do {
        q = rand() % 100 + 50; // another random prime candidate
    } while (!isPrime(q) || p == q);

    long long n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    long long e = 3; // common choice for e
    while (gcd(e, phi) != 1) {
        e += 2; // ensure odd values for e
    }
    
    long long d = modInverse(e, phi);
    
    RSAKey key = {n, e, d};
    return key;
}

// Encrypt the message using public key
long long encrypt(long long message, long long e, long long n) {
    return power(message, e, n);
}

// Decrypt the message using private key
long long decrypt(long long ciphertext, long long d, long long n) {
    return power(ciphertext, d, n);
}

// Main function
int main() {
    printf("=== Welcome to Futuristic RSA Encryptor ===\n");
    
    // Generate RSA keys
    RSAKey rsaKey = generateRSAKeys();
    
    printf("Public Key: (e: %lld, n: %lld)\n", rsaKey.e, rsaKey.n);
    printf("Private Key: (d: %lld, n: %lld)\n\n", rsaKey.d, rsaKey.n);
    
    // Input for message
    long long message;
    printf("Enter a message to encrypt (as a number): ");
    scanf("%lld", &message);
    
    // Encrypting the message
    long long encryptedMessage = encrypt(message, rsaKey.e, rsaKey.n);
    printf("Encrypted Message: %lld\n", encryptedMessage);
    
    // Decrypting the message
    long long decryptedMessage = decrypt(encryptedMessage, rsaKey.d, rsaKey.n);
    printf("Decrypted Message: %lld\n", decryptedMessage);
    
    if (message == decryptedMessage) {
        printf("Success: The decrypted message matches the original message!\n");
    } else {
        printf("Error: The decrypted message does not match the original message.\n");
    }
    
    printf("=== Thank You for Using Futuristic RSA Encryptor ===\n");
    return 0;
}