//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

long long find_mod_inverse(long long a, long long m) {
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

void generate_keys(long long *public_key, long long *private_key, long long *modulus) {
    long long p = 61;  // Choose a prime number
    long long q = 53;  // Choose a different prime number
    *modulus = p * q;  // n = pq
    
    long long phi = (p - 1) * (q - 1); // Euler's totient function

    *public_key = 17; // Choose e, such that 1 < e < phi and gcd(e, phi) = 1
    while (gcd(*public_key, phi) != 1) {
        (*public_key)++;
    }

    *private_key = find_mod_inverse(*public_key, phi); // Compute d
}

long long encrypt(long long plaintext, long long public_key, long long modulus) {
    return mod_exp(plaintext, public_key, modulus);
}

long long decrypt(long long ciphertext, long long private_key, long long modulus) {
    return mod_exp(ciphertext, private_key, modulus);
}

int main() {
    long long public_key, private_key, modulus;
    
    generate_keys(&public_key, &private_key, &modulus);
  
    printf("Public Key: (e: %lld, n: %lld)\n", public_key, modulus);
    printf("Private Key: (d: %lld, n: %lld)\n", private_key, modulus);

    char message[] = "HELLO";
    printf("Original Message: %s\n", message);

    long long encrypted_message[strlen(message)];
    
    for (int i = 0; i < strlen(message); i++) {
        long long num = (long long)(message[i] - 'A' + 1); // Convert char to number (A=1, B=2, ..., Z=26)
        encrypted_message[i] = encrypt(num, public_key, modulus);
        printf("Encrypted '%c' to %lld\n", message[i], encrypted_message[i]);
    }

    printf("\nDecrypting message...\n");
    printf("Decrypted Message: ");
    for (int i = 0; i < strlen(message); i++) {
        long long decrypted_num = decrypt(encrypted_message[i], private_key, modulus);
        printf("%c", (char)(decrypted_num + 'A' - 1)); // Convert number back to char
    }
    
    printf("\n");
    
    return 0;
}