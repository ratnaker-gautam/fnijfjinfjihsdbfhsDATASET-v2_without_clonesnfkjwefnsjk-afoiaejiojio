//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

long long mod_inverse(long long a, long long m) {
    a %= m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return -1;
}

long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

void generate_keys(long long *public_key, long long *private_key, long long *n) {
    long long p = 61, q = 53; // You can replace these with prime generation logic
    *n = p * q;
    long long φ = (p - 1) * (q - 1);
    
    long long e = 3;
    while (gcd(e, φ) != 1){
        e += 2;
    }
    
    *public_key = e;
    *private_key = mod_inverse(e, φ);
}

long long encrypt(long long plaintext, long long public_key, long long n) {
    return power(plaintext, public_key, n);
}

long long decrypt(long long ciphertext, long long private_key, long long n) {
    return power(ciphertext, private_key, n);
}

int main() {
    long long public_key, private_key, n;
    generate_keys(&public_key, &private_key, &n);
    
    printf("Public Key (e): %lld\n", public_key);
    printf("Private Key (d): %lld\n", private_key);
    printf("Modulus (n): %lld\n", n);
    
    long long plaintext;
    printf("Enter a plaintext number (0 to %lld): ", n-1);
    scanf("%lld", &plaintext);
    
    if (plaintext < 0 || plaintext >= n) {
        printf("Error: plaintext must be in range 0 to %lld.\n", n-1);
        return 1;
    }
    
    long long ciphertext = encrypt(plaintext, public_key, n);
    printf("Encrypted ciphertext: %lld\n", ciphertext);
    
    long long decrypted_plaintext = decrypt(ciphertext, private_key, n);
    printf("Decrypted plaintext: %lld\n", decrypted_plaintext);
    
    return 0;
}