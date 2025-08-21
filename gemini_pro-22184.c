//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define KEY_SIZE 1024

/* Util functions */
int gcd(int a, int b) { return b ? gcd(b, a % b) : a; }
int mod_inv(int a, int m) {
    int x, y, gcd;
    gcd = extended_gcd(a, m, &x, &y);
    return (x % m + m) % m;
}
int extended_gcd(int a, int b, int *x, int *y) {
    if (b == 0) { *x = 1; *y = 0; return a; }
    int x1, y1, gcd;
    gcd = extended_gcd(b, a % b, &x1, &y1);
    *x = y1; *y = x1 - (a / b) * y1;
    return gcd;
}
int is_prime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    int i;
    for (i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;
    return 1;
}
int rand_range(int min, int max) {
    return min + (rand() % (max - min + 1));
}

/* Key generation functions */
void generate_primes(int *p, int *q) {
    int p_found = 0, q_found = 0;
    while (!p_found || !q_found) {
        int n;
        n = rand_range(100, 999);
        if (!p_found && is_prime(n) && n % 4 == 3) { *p = n; p_found = 1; }
        n = rand_range(100, 999);
        if (!q_found && is_prime(n) && n % 4 == 3) { *q = n; q_found = 1; }
    }
}
void generate_keys(int p, int q, int *n, int *e, int *d) {
    *n = p * q;
    int phi_n = (p - 1) * (q - 1);
    *e = rand_range(1, phi_n - 1);
    while (gcd(*e, phi_n) != 1) *e = rand_range(1, phi_n - 1);
    *d = mod_inv(*e, phi_n);
}

/* RSA encryption and decryption functions */
int encrypt(int m, int e, int n) { return (int)pow(m, e) % n; }
int decrypt(int c, int d, int n) { return (int)pow(c, d) % n; }

/* Main */
int main() {
    int p, q, n, e, d;
    generate_primes(&p, &q);
    generate_keys(p, q, &n, &e, &d);

    printf("Public key: (%d, %d)\n", n, e);
    printf("Private key: (%d, %d)\n", n, d);

    int m = 123;
    printf("Message: %d\n", m);

    int c = encrypt(m, e, n);
    printf("Ciphertext: %d\n", c);

    int dm = decrypt(c, d, n);
    printf("Decrypted message: %d\n", dm);

    return 0;
}