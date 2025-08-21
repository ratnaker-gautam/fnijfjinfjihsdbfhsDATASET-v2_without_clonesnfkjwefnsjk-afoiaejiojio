//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

long long gcd(long long a, long long b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

long long mod_inverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1;
}

long long power(long long x, long long y, long long p) {
    long long result = 1;
    x = x % p;
    while (y > 0) {
        if (y & 1)
            result = (result * x) % p;
        y = y >> 1;
        x = (x * x) % p;
    }
    return result;
}

long long is_prime(long long n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    }
    return 1;
}

long long generate_prime() {
    long long num;
    srand(time(NULL));
    do {
        num = rand() % 100 + 50; // Random number between 50 and 149
    } while (!is_prime(num));
    return num;
}

void generate_keypair(long long *n, long long *e, long long *d) {
    long long p = generate_prime();
    long long q = generate_prime();
    *n = p * q;
    long long phi = (p - 1) * (q - 1);

    // Choose e
    *e = 3;
    while (gcd(*e, phi) != 1) {
        *e += 2; // increment e by 2 to keep it odd
    }

    // Calculate d
    *d = mod_inverse(*e, phi);
}

long long encrypt(long long plaintext, long long e, long long n) {
    return power(plaintext, e, n);
}

long long decrypt(long long ciphertext, long long d, long long n) {
    return power(ciphertext, d, n);
}

int main() {
    long long n, e, d;

    // Generate key pair
    generate_keypair(&n, &e, &d);
    
    printf("Public Key: (e: %lld, n: %lld)\n", e, n);
    printf("Private Key: (d: %lld)\n\n", d);

    // Example of encrypting and decrypting a message
    long long plaintext;
    printf("Enter a number to encrypt: ");
    scanf("%lld", &plaintext);

    long long ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted: %lld\n", ciphertext);

    long long decrypted = decrypt(ciphertext, d, n);
    printf("Decrypted: %lld\n", decrypted);

    if (plaintext == decrypted) {
        printf("Success: Decrypted message matches the original plaintext!\n");
    } else {
        printf("Error: Decrypted message does not match the original plaintext.\n");
    }

    return 0;
}