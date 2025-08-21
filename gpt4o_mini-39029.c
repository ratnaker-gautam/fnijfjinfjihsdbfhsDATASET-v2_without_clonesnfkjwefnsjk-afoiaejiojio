//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

long gcd(long a, long b) {
    while (b != 0) {
        long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

long mod_inverse(long a, long m) {
    a = a % m;
    for (long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1;
}

long power(long base, long exp, long mod) {
    long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) { // If exp is odd
            result = (result * base) % mod;
        }
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

void generate_keys(long *n, long *e, long *d) {
    long p = 61; // Typically, these would be randomly generated large primes
    long q = 53; // For simplicity, we use small primes
    *n = p * q; // n = p * q
    long phi = (p - 1) * (q - 1); // φ(n) = (p-1)*(q-1)

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    *e = 3; // For simplicity, choose small e
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Compute d such that d * e ≡ 1 (mod φ(n))
    *d = mod_inverse(*e, phi);
}

long encrypt(long plaintext, long e, long n) {
    return power(plaintext, e, n);
}

long decrypt(long ciphertext, long d, long n) {
    return power(ciphertext, d, n);
}

int main() {
    long n, e, d;
    generate_keys(&n, &e, &d);

    printf("Public Key: (e = %ld, n = %ld)\n", e, n);
    printf("Private Key: (d = %ld, n = %ld)\n", d, n);

    long message;
    printf("Enter a message (integer) to encrypt (max %ld): ", n - 1);
    scanf("%ld", &message);

    if (message < 0 || message >= n) {
        printf("Message must be non-negative and less than %ld.\n", n);
        return 1;
    }

    long encrypted_msg = encrypt(message, e, n);
    printf("Encrypted message: %ld\n", encrypted_msg);

    long decrypted_msg = decrypt(encrypted_msg, d, n);
    printf("Decrypted message: %ld\n", decrypted_msg);

    return 0;
}