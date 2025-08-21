//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to compute the greatest common divisor (gcd)
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to compute power with modulus
unsigned long long power_mod(unsigned long long base, unsigned long long exp, unsigned long long mod) {
    unsigned long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1; // equivalent to exp /= 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate a prime number (very simple approach)
int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

// Function to find a random prime number in the range 100 to 200
int generate_prime() {
    int num;
    do {
        num = rand() % 101 + 100; // random number between 100 and 200
    } while (!is_prime(num));
    return num;
}

// Function to generate RSA key pair
void generate_keypair(int *n, int *e, int *d) {
    srand(time(0));
    int p = generate_prime();
    int q = generate_prime();
    *n = p * q;
    int phi = (p - 1) * (q - 1);
    
    // Choose e
    for (*e = 3; *e < phi; *e += 2) {
        if (gcd(*e, phi) == 1) break;
    }
    
    // Compute d
    for (*d = 1; (*d * *e) % phi != 1; (*d)++);
}

// Function to encrypt the plaintext
unsigned long long encrypt(unsigned long long plaintext, int e, int n) {
    return power_mod(plaintext, e, n);
}

// Function to decrypt the ciphertext
unsigned long long decrypt(unsigned long long ciphertext, int d, int n) {
    return power_mod(ciphertext, d, n);
}

int main() {
    int n, e, d;
    generate_keypair(&n, &e, &d);

    printf("Public Key: (n=%d, e=%d)\n", n, e);
    printf("Private Key: (n=%d, d=%d)\n", n, d);

    unsigned long long plaintext;
    printf("Enter a message to encrypt (numeric only): ");
    scanf("%llu", &plaintext);

    unsigned long long ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted message: %llu\n", ciphertext);

    unsigned long long decrypted_message = decrypt(ciphertext, d, n);
    printf("Decrypted message: %llu\n", decrypted_message);

    return 0;
}