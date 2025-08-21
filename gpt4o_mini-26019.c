//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1; // Divide by 2
        base = (base * base) % mod;
    }
    return result;
}

long long generate_prime(int bit_length) {
    long long prime;
    int is_prime;
    do {
        prime = rand() % (1 << bit_length);
        is_prime = 1;
        for (long long i = 2; i <= sqrt(prime); i++) {
            if (prime % i == 0) {
                is_prime = 0;
                break;
            }
        }
    } while (!is_prime || prime < 2);
    return prime;
}

void generate_keys(long long *e, long long *d, long long *n) {
    long long p = generate_prime(10);
    long long q = generate_prime(10);
    *n = p * q;
    long long phi = (p - 1) * (q - 1);

    // Choose e
    *e = 3;
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Calculate d
    long long k = 1;
    while (1) {
        k += phi;
        if (k % *e == 0) {
            *d = k / *e;
            break;
        }
    }
}

void encrypt(long long e, long long n, char *message, long long *encrypted) {
    for (int i = 0; i < strlen(message); i++) {
        encrypted[i] = mod_exp(message[i], e, n);
    }
}

void decrypt(long long d, long long n, long long *encrypted, char *decrypted, int length) {
    for (int i = 0; i < length; i++) {
        decrypted[i] = (char)mod_exp(encrypted[i], d, n);
    }
    decrypted[length] = '\0'; // Null-terminate the string
}

int main() {
    srand(time(NULL)); // Seed random number generator
    long long e, d, n;

    generate_keys(&e, &d, &n);
    printf("Public Key: (e: %lld, n: %lld)\n", e, n);
    printf("Private Key: (d: %lld, n: %lld)\n", d, n);

    char message[] = "HELLO";
    long long encrypted[100]; // Assuming maximum message length 100 characters
    printf("Original Message: %s\n", message);

    encrypt(e, n, message, encrypted);
    printf("Encrypted Message: ");
    for (int i = 0; i < strlen(message); i++) {
        printf("%lld ", encrypted[i]);
    }
    printf("\n");

    char decrypted[100];
    decrypt(d, n, encrypted, decrypted, strlen(message));
    printf("Decrypted Message: %s\n", decrypted);

    return 0;
}