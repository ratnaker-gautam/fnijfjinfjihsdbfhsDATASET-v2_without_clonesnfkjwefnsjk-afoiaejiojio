//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

long long int gcd(long long int a, long long int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

long long int mod_inverse(long long int a, long long int m) {
    long long int m0 = m, t, q;
    long long int x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0)
        x1 += m0;

    return x1;
}

long long int power(long long int x, unsigned long long int y, long long int p) {
    long long int res = 1; 
    x = x % p; 
    while (y > 0) {
        if (y & 1)
            res = (res * x) % p;
        y = y >> 1;
        x = (x * x) % p;
    }
    return res;
}

long long int generate_prime(int bit_len) {
    long long int prime;
    int found = 0;

    while (!found) {
        prime = rand() % (1 << bit_len) + (1 << (bit_len - 1));
        found = 1;
        for (long long int i = 2; i <= sqrt(prime); i++) {
            if (prime % i == 0) {
                found = 0;
                break;
            }
        }
    }
    return prime;
}

void generate_keys(long long int *n, long long int *e, long long int *d) {
    long long int p = generate_prime(10); // 10 bits prime
    long long int q = generate_prime(10); // 10 bits prime

    *n = p * q;
    long long int phi = (p - 1) * (q - 1);

    do {
        *e = rand() % (phi - 2) + 2;  // e range [2, phi)
    } while (gcd(*e, phi) != 1);

    *d = mod_inverse(*e, phi);
}

long long int encrypt(long long int message, long long int e, long long int n) {
    return power(message, e, n);
}

long long int decrypt(long long int cipher, long long int d, long long int n) {
    return power(cipher, d, n);
}

int main() {
    srand(time(0));

    long long int n, e, d;
    generate_keys(&n, &e, &d);
    
    printf("Public Key (n, e): (%lld, %lld)\n", n, e);
    printf("Private Key (d): %lld\n", d);

    long long int message;
    printf("Enter a message to encrypt (numeric): ");
    scanf("%lld", &message);

    long long int cipher = encrypt(message, e, n);
    printf("Encrypted message: %lld\n", cipher);

    long long int decrypted_message = decrypt(cipher, d, n);
    printf("Decrypted message: %lld\n", decrypted_message);

    return 0;
}