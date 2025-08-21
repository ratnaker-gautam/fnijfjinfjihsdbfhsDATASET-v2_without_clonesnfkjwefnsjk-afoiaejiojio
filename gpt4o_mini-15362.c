//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

long gcd(long a, long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

long mod_exp(long base, long exp, long mod) {
    long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

long generate_prime(int max) {
    long prime;
    int is_prime;
    srand(time(NULL));

    while (1) {
        prime = rand() % max + 2; // Random number between 2 and max
        is_prime = 1;
        for (long i = 2; i <= sqrt(prime); i++) {
            if (prime % i == 0) {
                is_prime = 0;
                break;
            }
        }
        if (is_prime) return prime;
    }
}

void generate_key_pair(long *e, long *d, long *n) {
    long p = generate_prime(50);
    long q = generate_prime(50);
    *n = p * q;
    long phi = (p - 1) * (q - 1);

    // Choose e
    *e = 3; // Small prime
    while (gcd(*e, phi) != 1) {
        *e += 2; // Increment e to find a coprime
    }

    // Calculate d
    long k = 1;
    while (1) {
        k = (k + phi) / *e;
        if (k * *e % phi == 1) {
            *d = k;
            break;
        }
    }
}

long encrypt(long message, long e, long n) {
    return mod_exp(message, e, n);
}

long decrypt(long ciphertext, long d, long n) {
    return mod_exp(ciphertext, d, n);
}

int main() {
    long e, d, n;
    generate_key_pair(&e, &d, &n);
    
    printf("Public Key (e, n): (%ld, %ld)\n", e, n);
    printf("Private Key (d): %ld\n", d);
    
    long message;
    printf("Enter a message (integer) to encrypt: ");
    scanf("%ld", &message);
    
    long encrypted = encrypt(message, e, n);
    printf("Encrypted Message: %ld\n", encrypted);
    
    long decrypted = decrypt(encrypted, d, n);
    printf("Decrypted Message: %ld\n", decrypted);
    
    return 0;
}