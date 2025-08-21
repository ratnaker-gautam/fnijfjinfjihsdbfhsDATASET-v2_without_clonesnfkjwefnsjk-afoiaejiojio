//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct {
    unsigned long long n;  // modulus
    unsigned long long e;  // public exponent
    unsigned long long d;  // private exponent
} KeyPair;

// Function to calculate gcd of two numbers
unsigned long long gcd(unsigned long long a, unsigned long long b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to generate a random prime number
unsigned long long generate_prime() {
    unsigned long long num;
    while (1) {
        num = (rand() % 100) + 50; // Random number between 50 and 149
        int is_prime = 1;
        for (unsigned long long i = 2; i <= sqrt(num); i++) {
            if (num % i == 0) {
                is_prime = 0; break;
            }
        }
        if (is_prime)
            return num;
    }
}

// Function to calculate modular exponentiation
unsigned long long mod_exp(unsigned long long base, unsigned long long exp, unsigned long long mod) {
    unsigned long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Function to find modular inverse using Extended Euclidean Algorithm
unsigned long long mod_inverse(unsigned long long a, unsigned long long m) {
    unsigned long long m0 = m, t, q;
    unsigned long long x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0)
        x1 += m0;

    return x1;
}

// Function to generate a RSA Keypair
KeyPair generate_keypair() {
    unsigned long long p = generate_prime();
    unsigned long long q = generate_prime();
    unsigned long long n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);

    unsigned long long e = 3; // Commonly used public exponent
    while (gcd(e, phi) != 1) {
        e++;
    }

    unsigned long long d = mod_inverse(e, phi);
    
    KeyPair key;
    key.n = n;
    key.e = e;
    key.d = d;
    return key;
}

// Function to encrypt a message
unsigned long long encrypt(unsigned long long message, KeyPair key) {
    return mod_exp(message, key.e, key.n);
}

// Function to decrypt a message
unsigned long long decrypt(unsigned long long cipher, KeyPair key) {
    return mod_exp(cipher, key.d, key.n);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
   
    // Generate RSA Keypair
    KeyPair my_keys = generate_keypair();
    printf("Public Key: (e: %llu, n: %llu)\n", my_keys.e, my_keys.n);
    printf("Private Key: (d: %llu)\n", my_keys.d);

    // Message to be encrypted
    unsigned long long message;
    printf("Enter message (as an integer): ");
    scanf("%llu", &message);

    // Encrypt the message
    unsigned long long cipher = encrypt(message, my_keys);
    printf("Encrypted Message: %llu\n", cipher);

    // Decrypt the message
    unsigned long long decrypted = decrypt(cipher, my_keys);
    printf("Decrypted Message: %llu\n", decrypted);

    if (decrypted == message) {
        printf("Success: The decrypted message matches the original message!\n");
    } else {
        printf("Error: Decrypted message does not match the original message.\n");
    }

    return 0;
}