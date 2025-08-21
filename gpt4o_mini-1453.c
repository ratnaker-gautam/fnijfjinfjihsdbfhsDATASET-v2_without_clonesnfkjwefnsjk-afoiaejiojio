//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PRIMES 100
#define BUFFER_SIZE 512

typedef struct {
    long long n;      // Public key (modulus)
    long long e;      // Public exponent
} PublicKey;

typedef struct {
    long long n;      // Private key (modulus)
    long long d;      // Private exponent
} PrivateKey;

// Function to calculate GCD
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to perform modular exponentiation
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp >>= 1;
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate prime numbers using Sieve of Eratosthenes
void generate_primes(long long *primes, int limit) {
    int is_prime[limit + 1];
    memset(is_prime, 1, sizeof(is_prime));
    is_prime[0] = is_prime[1] = 0; // 0 and 1 are not primes

    for (int i = 2; i * i <= limit; i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                is_prime[j] = 0;
            }
        }
    }

    int index = 0;
    for (int i = 2; i <= limit; i++) {
        if (is_prime[i]) {
            primes[index++] = i;
        }
    }
}

// Function to calculate modular inverse
long long mod_inverse(long long a, long long m) {
    long long m0 = m, t, q;
    long long x0 = 0, x1 = 1;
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

// Function to generate RSA keys
void generate_keys(PublicKey *pubkey, PrivateKey *privkey) {
    long long p, q, n, phi, e, d;
    long long primes[MAX_PRIMES];
    long long prime_limit = 100;
    
    generate_primes(primes, prime_limit);

    p = primes[rand() % (prime_limit / 2)];
    q = primes[(rand() % (prime_limit / 2)) + (prime_limit / 2)];
    
    n = p * q;
    phi = (p - 1) * (q - 1);
    
    // Choose e
    e = 3;
    while (gcd(e, phi) != 1) {
        e += 2; // Ensuring e is odd
    }

    d = mod_inverse(e, phi);

    pubkey->n = n;
    pubkey->e = e;
    privkey->n = n;
    privkey->d = d;
}

// Function to encrypt a message using public key
long long encrypt(long long message, PublicKey pubkey) {
    return power(message, pubkey.e, pubkey.n);
}

// Function to decrypt a message using private key
long long decrypt(long long cipher, PrivateKey privkey) {
    return power(cipher, privkey.d, privkey.n);
}

// Simple program to demonstrate RSA
int main() {
    PublicKey pubkey;
    PrivateKey privkey;

    srand(time(NULL));
    generate_keys(&pubkey, &privkey);

    printf("Public Key: (n: %lld, e: %lld)\n", pubkey.n, pubkey.e);
    printf("Private Key: (n: %lld, d: %lld)\n", privkey.n, privkey.d);

    printf("Enter a message (numeric only): ");
    long long message;
    scanf("%lld", &message);

    long long cipher = encrypt(message, pubkey);
    printf("Encrypted Message: %lld\n", cipher);

    long long decrypted_message = decrypt(cipher, privkey);
    printf("Decrypted Message: %lld\n", decrypted_message);

    return 0;
}