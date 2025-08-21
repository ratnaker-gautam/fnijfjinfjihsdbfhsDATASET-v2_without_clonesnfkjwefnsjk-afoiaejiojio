//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

// Function prototypes
long gcd(long a, long b);
long modInverse(long a, long m);
long power(long x, long y, long p);
void generateKeys(long *e, long *d, long *n);
long encrypt(long plain_text, long e, long n);
long decrypt(long cipher_text, long d, long n);

int main() {
    printf("🚀 Welcome to the RSA Public-Key Crypto System! 🚀\n");
    
    long e, d, n;
    generateKeys(&e, &d, &n);
    
    printf("🔑 Public Key: (e: %ld, n: %ld)\n", e, n);
    printf("🔑 Private Key: (d: %ld, n: %ld)\n", d, n);

    long plain_text;
    printf("📝 Enter a number to encrypt (plain text): ");
    scanf("%ld", &plain_text);

    long cipher_text = encrypt(plain_text, e, n);
    printf("🔒 Encrypted Text (Cipher Text): %ld\n", cipher_text);

    long decrypted_text = decrypt(cipher_text, d, n);
    printf("🔓 Decrypted Text (Plain Text): %ld\n", decrypted_text);

    return 0;
}

long gcd(long a, long b) {
    while(b != 0) {
        long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

long modInverse(long a, long m) {
    long m0 = m, t, q;
    long x0 = 0, x1 = 1;
    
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

long power(long x, long y, long p) {
    long res = 1; 
    x = x % p; 
    if (x == 0) return 0; 
    while (y > 0) {
        if (y & 1) res = (res * x) % p;
        y = y >> 1; 
        x = (x * x) % p;
    }
    return res;
}

void generateKeys(long *e, long *d, long *n) {
    long p = 61; // Prime number
    long q = 53; // Prime number
    *n = p * q; 
    long phi = (p - 1) * (q - 1);
    
    *e = 17; // Commonly used prime exponent
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }
    
    *d = modInverse(*e, phi);
}

long encrypt(long plain_text, long e, long n) {
    return power(plain_text, e, n);
}

long decrypt(long cipher_text, long d, long n) {
    return power(cipher_text, d, n);
}