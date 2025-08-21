//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    long long n; // Modulus
    long long e; // Public exponent
    long long d; // Private exponent
} RSAKeyPair;

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

long long mod_inverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Inverse does not exist
}

RSAKeyPair generate_keypair(int p, int q) {
    RSAKeyPair keypair;
    keypair.n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    // Choose e
    keypair.e = 3; // Small odd value
    while (gcd(keypair.e, phi) != 1) {
        keypair.e += 2;
    }
    
    // Compute d
    keypair.d = mod_inverse(keypair.e, phi);
    
    return keypair;
}

long long encrypt(long long plaintext, long long e, long long n) {
    long long result = 1;
    plaintext = plaintext % n;
    
    while (e > 0) {
        if (e % 2 == 1) {
            result = (result * plaintext) % n;
        }
        e = e >> 1; // Equivalent to dividing by 2
        plaintext = (plaintext * plaintext) % n;
    }
    
    return result;
}

long long decrypt(long long ciphertext, long long d, long long n) {
    long long result = 1;
    ciphertext = ciphertext % n;
    
    while (d > 0) {
        if (d % 2 == 1) {
            result = (result * ciphertext) % n;
        }
        d = d >> 1; // Equivalent to dividing by 2
        ciphertext = (ciphertext * ciphertext) % n;
    }
    
    return result;
}

int main() {
    int p = 61; // A prime number
    int q = 53; // Another prime number
    
    RSAKeyPair keypair = generate_keypair(p, q);
    
    printf("Public Key: (e: %lld, n: %lld)\n", keypair.e, keypair.n);
    printf("Private Key: (d: %lld, n: %lld)\n", keypair.d, keypair.n);
    
    long long plaintext = 123; // Example plaintext
    printf("Plaintext: %lld\n", plaintext);
    
    long long ciphertext = encrypt(plaintext, keypair.e, keypair.n);
    printf("Ciphertext: %lld\n", ciphertext);
    
    long long decryptedtext = decrypt(ciphertext, keypair.d, keypair.n);
    printf("Decrypted text: %lld\n", decryptedtext);
    
    return 0;
}