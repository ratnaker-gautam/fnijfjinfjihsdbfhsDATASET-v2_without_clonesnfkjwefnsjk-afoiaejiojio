//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX 500  // Maximum size for the key storage
#define MAX_MESSAGE 256  // Maximum size for a message

// Struct to represent a public key
typedef struct {
    unsigned long long e;  // public exponent
    unsigned long long n;  // modulus
} PublicKey;

// Struct to represent a private key
typedef struct {
    unsigned long long d;  // private exponent
    unsigned long long n;  // modulus
} PrivateKey;

// Function to compute GCD using the Euclidean algorithm
unsigned long long gcd(unsigned long long a, unsigned long long b) {
    while (b != 0) {
        unsigned long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to compute modular exponentiation
unsigned long long modExp(unsigned long long base, unsigned long long exp, unsigned long long mod) {
    unsigned long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1;  // Divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate RSA keys
void generateKeys(PublicKey *pubkey, PrivateKey *privkey, unsigned long long p, unsigned long long q) {
    pubkey->n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);
    
    pubkey->e = 3; // Small public exponent
    while (gcd(pubkey->e, phi) != 1) {
        pubkey->e += 2; // Ensure e is odd
    }
    
    // Compute d
    unsigned long long k = 1;
    while ((k * phi + 1) % pubkey->e != 0) {
        k++;
    }
    privkey->d = (k * phi + 1) / pubkey->e;
    privkey->n = pubkey->n;
}

// Function to encrypt a message using the public key
unsigned long long encrypt(PublicKey pubkey, unsigned long long message) {
    return modExp(message, pubkey.e, pubkey.n);
}

// Function to decrypt a message using the private key
unsigned long long decrypt(PrivateKey privkey, unsigned long long ciphertext) {
    return modExp(ciphertext, privkey.d, privkey.n);
}

// A function to simulate the wasteland survivor's message encryption
void lostCommunication() {
    printf("Amidst the wasteland, data creates bonds...\n");
    
    unsigned long long p = 61;  // Example prime number
    unsigned long long q = 53;   // Example prime number
    PublicKey pubkey;
    PrivateKey privkey;

    generateKeys(&pubkey, &privkey, p, q);
    
    char message[MAX_MESSAGE];
    printf("Enter a message as an integer (number to encrypt): ");
    fgets(message, MAX_MESSAGE, stdin);
    unsigned long long messageInt = strtoull(message, NULL, 10);
    
    printf("Encrypting message... ");
    unsigned long long encrypted = encrypt(pubkey, messageInt);
    printf("Encrypted message: %llu\n", encrypted);

    printf("Decrypting message... ");
    unsigned long long decrypted = decrypt(privkey, encrypted);
    printf("Decrypted message: %llu\n", decrypted);
    
    if (messageInt == decrypted) {
        printf("Communications secure, survivor!\n");
    } else {
        printf("Warning! Message integrity compromised!\n");
    }
}

int main() {
    printf("Welcome to the Post-Apocalyptic Communication System\n");
    printf("Only the worthy shall send messages...\n");
    lostCommunication();
    printf("May the remnants of humanity thrive!\n");

    return 0;
}