//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    long long n;
    long long e;
    long long d;
} RSAKey;

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long long modular_inverse(long long a, long long m) {
    long long m0 = m, t, q;
    long long x0 = 0, x1 = 1;

    if (m == 1) return 0;

    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0) x1 += m0;

    return x1;
}

long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    
    while (exp > 0) {
        if (exp % 2 == 1) result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

int is_prime(long long num) {
    if (num <= 1) return 0;
    if (num <= 3) return 1;
    if (num % 2 == 0 || num % 3 == 0) return 0;
    
    for (long long i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0)
            return 0;
    }
    return 1;
}

long long generate_prime(long long lower, long long upper) {
    long long prime;
    do {
        prime = (rand() % (upper - lower + 1)) + lower;
    } while (!is_prime(prime));
    return prime;
}

RSAKey generate_keypair(long long p, long long q) {
    RSAKey keypair;

    keypair.n = p * q;
    long long phi = (p - 1) * (q - 1);

    keypair.e = 65537; // Common public exponent
    keypair.d = modular_inverse(keypair.e, phi);

    return keypair;
}

long long encrypt(long long plaintext, long long e, long long n) {
    return power(plaintext, e, n);
}

long long decrypt(long long ciphertext, long long d, long long n) {
    return power(ciphertext, d, n);
}

void print_keys(RSAKey keypair) {
    printf("Public Key: (e: %lld, n: %lld)\n", keypair.e, keypair.n);
    printf("Private Key: (d: %lld, n: %lld)\n", keypair.d, keypair.n);
}

int main() {
    srand(time(NULL));

    long long lower = 1000;
    long long upper = 5000;

    long long p = generate_prime(lower, upper);
    long long q = generate_prime(lower, upper);
    while (p == q) {
        q = generate_prime(lower, upper);
    }

    RSAKey keypair = generate_keypair(p, q);
    print_keys(keypair);

    long long plaintext;
    printf("Enter a plaintext number (0 to %lld to encrypt: ", keypair.n);
    scanf("%lld", &plaintext);
    
    long long ciphertext = encrypt(plaintext, keypair.e, keypair.n);
    printf("Encrypted: %lld\n", ciphertext);

    long long decryptedtext = decrypt(ciphertext, keypair.d, keypair.n);
    printf("Decrypted: %lld\n", decryptedtext);

    return 0;
}