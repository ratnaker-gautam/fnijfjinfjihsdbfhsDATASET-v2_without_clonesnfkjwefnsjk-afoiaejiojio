//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate the greatest common divisor (GCD) of two numbers
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to calculate the modular multiplicative inverse of a number
int mod_inv(int a, int m) {
    int x, y, gcd_val;
    extended_gcd(a, m, &x, &y, &gcd_val);
    if (gcd_val != 1) {
        printf("Modular inverse does not exist.\n");
        return -1;
    }
    return (x % m + m) % m;
}

// Function to perform the extended Euclidean algorithm
void extended_gcd(int a, int b, int *x, int *y, int *gcd) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        *gcd = a;
    } else {
        int x1, y1, gcd_val;
        extended_gcd(b, a % b, &x1, &y1, &gcd_val);
        *x = y1;
        *y = x1 - (a / b) * y1;
        *gcd = gcd_val;
    }
}

// Function to generate a random prime number of a given bit length
int gen_prime(int bits) {
    int prime;
    do {
        prime = rand() % (1 << bits);
        prime |= 1;  // Make sure the number is odd
    } while (!is_prime(prime));
    return prime;
}

// Function to check if a number is prime
int is_prime(int n) {
    if (n <= 1)
        return 0;
    if (n <= 3)
        return 1;
    if (n % 2 == 0 || n % 3 == 0)
        return 0;
    int i = 5;
    while (i * i <= n) {
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;
        i += 6;
    }
    return 1;
}

// Function to generate a public-private key pair
void gen_keys(int *p, int *q, int *e, int *d, int bits) {
    *p = gen_prime(bits / 2);
    *q = gen_prime(bits / 2);
    *e = 65537;  // Choose a common public exponent e
    int phi = (*p - 1) * (*q - 1);
    *d = mod_inv(*e, phi);
}

// Function to encrypt a message using the public key
int encrypt(int m, int e, int n) {
    return powm(m, e, n);
}

// Function to decrypt a message using the private key
int decrypt(int c, int d, int n) {
    return powm(c, d, n);
}

// Function to calculate the modular exponentiation using the square-and-multiply algorithm
int powm(int base, int exponent, int mod) {
    int result = 1;
    while (exponent > 0) {
        if (exponent % 2 == 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exponent /= 2;
    }
    return result;
}

int main() {
    int p, q, e, d, bits = 1024;
    gen_keys(&p, &q, &e, &d, bits);
    printf("Public Key: (%d, %d)\n", e, p * q);
    printf("Private Key: (%d, %d)\n", d, p * q);
    int message = 12345;
    int encrypted = encrypt(message, e, p * q);
    int decrypted = decrypt(encrypted, d, p * q);
    printf("Original Message: %d\n", message);
    printf("Encrypted Message: %d\n", encrypted);
    printf("Decrypted Message: %d\n", decrypted);
    return 0;
}