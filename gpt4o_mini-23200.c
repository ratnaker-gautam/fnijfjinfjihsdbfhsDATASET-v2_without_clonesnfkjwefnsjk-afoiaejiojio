//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to generate a random prime number
int is_prime(int n) {
    if (n <= 1)
        return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

// Function to generate a random prime number within a range
int generate_random_prime(int start, int end) {
    int prime;
    do {
        prime = rand() % (end - start + 1) + start;
    } while (!is_prime(prime));
    return prime;
}

// Function to compute gcd of two numbers
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to compute modular exponentiation
int mod_exp(int base, int exp, int mod) {
    int result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) 
            result = (result * base) % mod;

        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Function to find modular multiplicative inverse using Extended Euclidean Algorithm
int mod_inverse(int a, int m) {
    int m0 = m, t, q;
    int x0 = 0, x1 = 1;

    if (m == 1) 
        return 0;

    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m;
        a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0) 
        x1 += m0;

    return x1;
}

// Function to generate RSA keys
void generate_keypair(int *e, int *d, int *n) {
    int p = generate_random_prime(100, 200);
    int q = generate_random_prime(100, 200);

    *n = p * q;
    int phi = (p - 1) * (q - 1);

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    do {
        *e = rand() % (phi - 2) + 2;
    } while (gcd(*e, phi) != 1);

    // Compute d
    *d = mod_inverse(*e, phi);
}

// Function to encrypt plaintext
int encrypt(int plaintext, int e, int n) {
    return mod_exp(plaintext, e, n);
}

// Function to decrypt ciphertext
int decrypt(int ciphertext, int d, int n) {
    return mod_exp(ciphertext, d, n);
}

int main() {
    srand(time(NULL));

    int e, d, n;
    generate_keypair(&e, &d, &n);

    printf("Generated RSA Key Pair:\n");
    printf("Public Key (e, n): (%d, %d)\n", e, n);
    printf("Private Key (d, n): (%d, %d)\n", d, n);

    int plaintext;
    printf("Enter plaintext (integer 0-999): ");
    scanf("%d", &plaintext);

    int ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted ciphertext: %d\n", ciphertext);

    int decrypted_plaintext = decrypt(ciphertext, d, n);
    printf("Decrypted plaintext: %d\n", decrypted_plaintext);

    return 0;
}