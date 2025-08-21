//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    unsigned long long n; // modulus
    unsigned long long e; // public exponent
} PublicKey;

typedef struct {
    unsigned long long n; // modulus
    unsigned long long d; // private exponent
} PrivateKey;

unsigned long long gcd(unsigned long long a, unsigned long long b) {
    while (b != 0) {
        unsigned long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

unsigned long long mod_inverse(unsigned long long a, unsigned long long m) {
    unsigned long long m0 = m, t, q;
    unsigned long long x0 = 0, x1 = 1;

    if (m == 1) return 0;

    while (a > 1) {
        q = a / m;
        t = m;

        m = a % m;
        a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0) x1 += m0;

    return x1;
}

unsigned long long power_mod(unsigned long long base, unsigned long long exp, unsigned long long mod) {
    unsigned long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) // If exp is odd
            result = (result * base) % mod;
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

void generate_keypair(PublicKey *pub, PrivateKey *priv, int p, int q) {
    pub->n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);

    // Choose e
    pub->e = 3; // simple small prime
    while (gcd(pub->e, phi) != 1)
        pub->e += 2; // Increment e until we find coprime

    // Calculate d
    priv->d = mod_inverse(pub->e, phi);
    priv->n = pub->n;
}

unsigned long long encrypt(PublicKey pub, unsigned long long plaintext) {
    return power_mod(plaintext, pub.e, pub.n);
}

unsigned long long decrypt(PrivateKey priv, unsigned long long ciphertext) {
    return power_mod(ciphertext, priv.d, priv.n);
}

int main() {
    srand(time(NULL));

    int p = 61; // Example prime number 1
    int q = 53; // Example prime number 2
    PublicKey pub;
    PrivateKey priv;
    
    generate_keypair(&pub, &priv, p, q);
    
    printf("Public Key: (n: %llu, e: %llu)\n", pub.n, pub.e);
    printf("Private Key: (n: %llu, d: %llu)\n", priv.n, priv.d);

    unsigned long long plaintext = 65; // Example message
    printf("Original Plaintext: %llu\n", plaintext);
    
    unsigned long long ciphertext = encrypt(pub, plaintext);
    printf("Encrypted Ciphertext: %llu\n", ciphertext);
    
    unsigned long long decryptedtext = decrypt(priv, ciphertext);
    printf("Decrypted Text: %llu\n", decryptedtext);

    if (plaintext == decryptedtext) {
        printf("Success: The decrypted text matches the original plaintext.\n");
    } else {
        printf("Failure: The decrypted text does not match the original plaintext.\n");
    }

    return 0;
}