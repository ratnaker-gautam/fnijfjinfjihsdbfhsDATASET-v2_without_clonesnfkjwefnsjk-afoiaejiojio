//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_PRIMES 1000

// Function to check whether a number is prime
int is_prime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    }
    return 1;
}

// Function to generate prime numbers
int generate_primes(int *primes, int max) {
    int count = 0;
    for (int i = 2; count < max; i++) {
        if (is_prime(i)) {
            primes[count++] = i;
        }
    }
    return count;
}

// Function to calculate the greatest common divisor (GCD)
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

// Function to compute modular exponentiation
long long mod_exp(int base, int exp, int mod) {
    long long result = 1;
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

// Function to find modular inverse using Extended Euclidean Algorithm
int mod_inverse(int a, int m) {
    int m0 = m, t, q;
    int x0 = 0, x1 = 1;
    if (m == 1) return 0;

    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m; 
        a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0) x1 += m0;
    return x1;
}

// Function to generate a public-private key pair
void generate_key_pair(int *public_key, int *private_key, int *n) {
    int primes[MAX_PRIMES];
    int prime_count = generate_primes(primes, MAX_PRIMES);
    
    // Randomly select two distinct primes
    int p = primes[rand() % prime_count];
    int q = primes[rand() % prime_count];
    while (p == q) q = primes[rand() % prime_count];

    *n = p * q; 
    int phi_n = (p - 1) * (q - 1);

    // Generate public key e
    int e = 3; 
    while (gcd(e, phi_n) != 1) {
        e += 2;
    }

    // Calculate private key d
    *private_key = mod_inverse(e, phi_n);
    public_key[0] = e;
    public_key[1] = *n;
}

// Function to encrypt a message
long long encrypt(int *public_key, int message) {
    return mod_exp(message, public_key[0], public_key[1]);
}

// Function to decrypt a message
long long decrypt(int *private_key, int n, long long cipher) {
    return mod_exp(cipher, *private_key, n);
}

// Main function for running the RSA algorithm
int main() {
    srand(time(0));
    int public_key[2]; 
    int private_key;
    int n;

    generate_key_pair(public_key, &private_key, &n);

    printf("Public Key: (e = %d, n = %d)\n", public_key[0], public_key[1]);
    printf("Private Key: d = %d\n", private_key);

    int message;
    printf("Enter a message (integer) to encrypt: ");
    scanf("%d", &message);

    long long cipher = encrypt(public_key, message);
    printf("Encrypted message: %lld\n", cipher);

    long long decrypted = decrypt(&private_key, n, cipher);
    printf("Decrypted message: %lld\n", decrypted);

    return 0;
}