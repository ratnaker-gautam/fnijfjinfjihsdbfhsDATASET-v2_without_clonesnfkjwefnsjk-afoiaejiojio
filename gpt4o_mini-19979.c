//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to compute GCD
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to find modular inverse
int mod_inverse(int e, int phi) {
    for (int d = 1; d < phi; d++) {
        if ((e * d) % phi == 1) {
            return d;
        }
    }
    return -1; 
}

// Function to generate prime numbers
int is_prime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

// Function to generate two distinct prime numbers
void generate_primes(int *p, int *q) {
    srand(time(NULL));
    *p = rand() % 100 + 50; // random prime near 50 to 150
    while (!is_prime(*p)) {
        *p = rand() % 100 + 50;
    }
    *q = rand() % 100 + 50; // random prime near 50 to 150
    while (!is_prime(*q) || *p == *q) { // ensure p and q are distinct
        *q = rand() % 100 + 50;
    }
}

// Function to encrypt a message
int encrypt(int message, int e, int n) {
    int c = 1;
    for (int i = 0; i < e; i++) {
        c = (c * message) % n;
    }
    return c;
}

// Function to decrypt a message
int decrypt(int cipher, int d, int n) {
    int m = 1;
    for (int i = 0; i < d; i++) {
        m = (m * cipher) % n;
    }
    return m;
}

int main() {
    int p, q, n, phi, e, d;
    
    // Generate two distinct prime numbers
    generate_primes(&p, &q);
    printf("Generated primes p = %d, q = %d\n", p, q);
    
    // Calculate n and phi
    n = p * q;
    phi = (p - 1) * (q - 1);
    printf("n = %d, phi(n) = %d\n", n, phi);
    
    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    e = 3; // Small public exponent
    while (gcd(e, phi) != 1) {
        e++;
    }
    printf("Public exponent e = %d\n", e);
    
    // Calculate d, the modular inverse of e
    d = mod_inverse(e, phi);
    printf("Calculated private exponent d = %d\n", d);
    
    // Encrypt a message
    int message;
    printf("Enter a message (an integer < %d): ", n);
    scanf("%d", &message);
    if (message >= n) {
        printf("Message must be less than n.\n");
        return 1;
    }
    int cipher = encrypt(message, e, n);
    printf("Encrypted message (cipher) = %d\n", cipher);
    
    // Decrypt the message
    int decrypted_message = decrypt(cipher, d, n);
    printf("Decrypted message = %d\n", decrypted_message);
    
    return 0;
}