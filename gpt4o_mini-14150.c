//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int mod_inverse(int a, int m) {
    int m0 = m, y = 0, x = 1;
    if (m == 1) return 0;

    while (a > 1) {
        int q = a / m;
        int t = m;

        m = a % m;
        a = t;
        t = y;

        y = x - q * y;
        x = t;
    }

    if (x < 0) x += m0;

    return x;
}

int is_prime(int num) {
    if (num <= 1) return 0;
    if (num <= 3) return 1;
    if (num % 2 == 0 || num % 3 == 0) return 0;

    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return 0;
    }
    return 1;
}

int generate_prime(int lower, int upper) {
    int prime;
    do {
        prime = (rand() % (upper - lower + 1)) + lower;
    } while (!is_prime(prime));
    return prime;
}

void generate_rsa_keys(int *public_key, int *private_key, int *n) {
    srand(time(NULL));

    int p = generate_prime(50, 100);
    int q = generate_prime(50, 100);

    *n = p * q;

    int phi = (p - 1) * (q - 1);
    *public_key = 7; // Common value for e
    while (gcd(*public_key, phi) != 1) {
        (*public_key)++;
    }

    *private_key = mod_inverse(*public_key, phi);
}

int power_mod(int base, int exp, int mod) {
    int result = 1;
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

int encrypt(int message, int public_key, int n) {
    return power_mod(message, public_key, n);
}

int decrypt(int cipher_text, int private_key, int n) {
    return power_mod(cipher_text, private_key, n);
}

int main() {
    int public_key, private_key, n;
    generate_rsa_keys(&public_key, &private_key, &n);

    printf("Public Key: %d\n", public_key);
    printf("Private Key: %d\n", private_key);
    printf("n: %d\n", n);

    int message;
    printf("Enter a message to encrypt (as an integer): ");
    scanf("%d", &message);

    int cipher_text = encrypt(message, public_key, n);
    printf("Encrypted Message: %d\n", cipher_text);

    int decrypted_message = decrypt(cipher_text, private_key, n);
    printf("Decrypted Message: %d\n", decrypted_message);

    return 0;
}