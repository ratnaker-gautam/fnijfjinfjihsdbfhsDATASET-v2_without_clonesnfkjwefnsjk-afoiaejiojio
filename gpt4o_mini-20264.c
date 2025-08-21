//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PRIME_COUNT 10
#define MESSAGE_SIZE 256

typedef struct {
    int p; // Large prime number
    int g; // Generator
    int private_key; // Private key
} PublicKey;

typedef struct {
    int c1; // Encrypted part 1
    int c2; // Encrypted part 2
} EncryptedMessage;

// Function prototypes
PublicKey generateKeys();
int power(int base, int exp, int mod);
EncryptedMessage encryptMessage(const PublicKey *pubKey, const char *message);
void decryptMessage(const PublicKey *pubKey, const EncryptedMessage *encrypted);
int findPrimitiveRoot(int p);
int isPrime(int n);

int main() {
    PublicKey pubKey = generateKeys(); // Key generation
    
    printf("Public Key (p, g): (%d, %d)\n", pubKey.p, pubKey.g);
    printf("Private Key: %d\n", pubKey.private_key);

    char message[MESSAGE_SIZE];
    printf("Enter a message to encrypt: ");
    fgets(message, MESSAGE_SIZE, stdin);
    
    // Remove newline
    size_t len = strlen(message);
    if (len > 0 && message[len - 1] == '\n') {
        message[len - 1] = '\0';
    }

    // Encrypt the message
    EncryptedMessage encrypted = encryptMessage(&pubKey, message);
    printf("Encrypted Message: c1 = %d, c2 = %d\n", encrypted.c1, encrypted.c2);

    // Decrypt the message
    decryptMessage(&pubKey, &encrypted);

    return 0;
}

// Generate public keys
PublicKey generateKeys() {
    PublicKey pubKey;
    srand(time(NULL)); // Seed the random number generator

    // Generate a large prime number p (for simplicity, use a small prime set)
    int primes[PRIME_COUNT] = {61, 67, 71, 73, 79, 83, 89, 97, 101, 103};
    pubKey.p = primes[rand() % PRIME_COUNT];

    // Generate a generator g
    pubKey.g = findPrimitiveRoot(pubKey.p); 

    // Generate a random private key
    pubKey.private_key = rand() % (pubKey.p - 1) + 1;

    return pubKey;
}

// Find primitive root under modulo p
int findPrimitiveRoot(int p) {
    for (int g = 2; g < p; g++) {
        if (isPrime(g)) {
            return g;
        }
    }
    return -1; // This should never happen for our small primes
}

// Check if a number is prime
int isPrime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i <= n / 2; i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

// Power function with modulus
int power(int base, int exp, int mod) {
    int result = 1;
    base = base % mod; // To eliminate large numbers
    while (exp > 0) {
        if (exp & 1) // If exp is odd
            result = (result * base) % mod;
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod; // Square the base
    }
    return result;
}

// Encrypt message
EncryptedMessage encryptMessage(const PublicKey *pubKey, const char *message) {
    EncryptedMessage encrypted;
    int k = rand() % (pubKey->p - 1) + 1; // Random number less than p
    encrypted.c1 = power(pubKey->g, k, pubKey->p);
    
    // Simulate message as an integer for encryption
    int message_as_int = strlen(message); // Simplistic representation
    encrypted.c2 = (message_as_int * power(1, pubKey->private_key, pubKey->p)) % pubKey->p; // Simplistic

    return encrypted;
}

// Decrypt the message
void decryptMessage(const PublicKey *pubKey, const EncryptedMessage *encrypted) {
    int s = power(encrypted->c1, pubKey->private_key, pubKey->p); // Shared secret
    int s_inv = power(s, pubKey->p - 2, pubKey->p); // Modular inverse

    int decrypted_value = (encrypted->c2 * s_inv) % pubKey->p; // Decrypted value (as int)
    
    printf("Decrypted Value (Simulated message length): %d\n", decrypted_value);
    printf("Decrypted Message (based on length): %s\n", decrypted_value > 0 ? "Message exists" : "No message"); 
}