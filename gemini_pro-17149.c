//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the public key and private key structures.
typedef struct {
    unsigned int n;
    unsigned int e;
} PublicKey;

typedef struct {
    unsigned int n;
    unsigned int d;
} PrivateKey;

// Declare the function prototypes.
PublicKey generatePublicKey(unsigned int p, unsigned int q);
PrivateKey generatePrivateKey(unsigned int p, unsigned int q);
unsigned int encrypt(unsigned int m, PublicKey publicKey);
unsigned int decrypt(unsigned int c, PrivateKey privateKey);

// Generate a public key.
PublicKey generatePublicKey(unsigned int p, unsigned int q) {
    PublicKey publicKey;
    publicKey.n = p * q;
    publicKey.e = 65537;
    return publicKey;
}

// Generate a private key.
PrivateKey generatePrivateKey(unsigned int p, unsigned int q) {
    PrivateKey privateKey;
    privateKey.n = p * q;
    privateKey.d = (p - 1) * (q - 1) / 65537;
    return privateKey;
}

// Encrypt a message.
unsigned int encrypt(unsigned int m, PublicKey publicKey) {
    return (unsigned int)pow(m, publicKey.e) % publicKey.n;
}

// Decrypt a message.
unsigned int decrypt(unsigned int c, PrivateKey privateKey) {
    return (unsigned int)pow(c, privateKey.d) % privateKey.n;
}

// Main function.
int main() {
    // Generate a public key and a private key.
    PublicKey publicKey = generatePublicKey(3, 7);
    PrivateKey privateKey = generatePrivateKey(3, 7);

    // Encrypt a message.
    unsigned int m = 123;
    unsigned int c = encrypt(m, publicKey);

    // Decrypt the message.
    unsigned int d = decrypt(c, privateKey);

    // Print the encrypted and decrypted messages.
    printf("Encrypted message: %u\n", c);
    printf("Decrypted message: %u\n", d);

    return 0;
}