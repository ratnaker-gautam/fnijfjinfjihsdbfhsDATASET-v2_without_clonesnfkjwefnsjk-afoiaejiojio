//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_PRIME 1000 
#define CIPHER_TEXT_LENGTH 128

// Function to check if a number is prime
int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i <= sqrt(num); ++i) {
        if (num % i == 0) return 0;
    }
    return 1;
}

// Function to find two distinct prime numbers
void generate_distinct_primes(int *p, int *q) {
    srand(time(0));
    do {
        *p = rand() % (MAX_PRIME - 2) + 2;
    } while (!is_prime(*p));
    
    do {
        *q = rand() % (MAX_PRIME - 2) + 2;
    } while (!is_prime(*q) || *q == *p);
}

// Function to calculate the greatest common divisor (GCD)
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function to calculate the modular inverse
int mod_inverse(int a, int m) {
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return -1;
}

// Function to encrypt a message using RSA
void encrypt_message(int public_key, int n, const char *message, char *cipher_text) {
    for (int i = 0; i < strlen(message); i++) {
        cipher_text[i] = (char)((int)message[i] ^ public_key % n); // Simplistic XOR encryption (for the sake of example)
    }
    cipher_text[strlen(message)] = '\0'; // Null-terminate the string
}

// Function to decrypt a message using RSA
void decrypt_message(int private_key, int n, const char *cipher_text, char *plain_text) {
    for (int i = 0; i < strlen(cipher_text); i++) {
        plain_text[i] = (char)((int)cipher_text[i] ^ private_key % n); // Decrypt using XOR
    }
    plain_text[strlen(cipher_text)] = '\0'; // Null-terminate the string
}

int main() {
    int p, q, n, phi, e, d;
    
    // Generate distinct primes
    generate_distinct_primes(&p, &q);
    
    printf("In the neon-drenched alleys of Neo-Tokyo...\n");
    printf("P: %d, Q: %d\n", p, q);
    
    // Calculate n and φ(n)
    n = p * q;
    phi = (p - 1) * (q - 1);
    
    // Choose a public exponent e
    e = 3; // For simplicity, assume e is small and co-prime to φ(n)
    while (gcd(e, phi) != 1) {
        e++;
    }
    
    // Calculate private exponent d
    d = mod_inverse(e, phi);
    
    printf("N: %d, PHI: %d\n", n, phi);
    printf("Public Key (e): %d\nPrivate Key (d): %d\n", e, d);
    
    const char *message = "Welcome to the dark side of the Net!";
    char cipher_text[CIPHER_TEXT_LENGTH];
    char decrypted_message[CIPHER_TEXT_LENGTH];
    
    printf("\n[Encrypting message...] \n");
    encrypt_message(e, n, message, cipher_text);
    printf("Cipher Text: %s\n", cipher_text);
    
    printf("\n[Decrypting message...] \n");
    decrypt_message(d, n, cipher_text, decrypted_message);
    printf("Decrypted Message: %s\n", decrypted_message);
    
    return 0;
}