//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to compute GCD
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to compute modular exponentiation
long long int mod_exp(long long int base, long long int exp, long long int mod) {
    long long int result = 1;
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

// Function to find a prime number in the specified range
int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

// Function to generate prime numbers
int generate_prime() {
    int prime;
    while (1) {
        prime = rand() % 100 + 50; // Generate a number between 50 and 150
        if (is_prime(prime)) {
            return prime;
        }
    }
}

// Function to generate RSA keys
void generate_keys(long long int *n, long long int *e, long long int *d) {
    srand(time(NULL));
    int p = generate_prime();
    int q = generate_prime();
    *n = p * q;
    long long int phi = (p - 1) * (q - 1);
    
    // Choose e
    *e = 3; // Commonly used small value
    
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }
    
    // Calculate d
    for (long long int k = 1; ; k++) {
        if ((1 + k * phi) % *e == 0) {
            *d = (1 + k * phi) / *e;
            break;
        }
    }
}

// Function to encrypt the message
long long int encrypt(long long int message, long long int e, long long int n) {
    return mod_exp(message, e, n);
}

// Function to decrypt the message
long long int decrypt(long long int ciphertext, long long int d, long long int n) {
    return mod_exp(ciphertext, d, n);
}

// Main function
int main() {
    long long int n, e, d;
    generate_keys(&n, &e, &d);
    
    printf("Public Key: (e: %lld, n: %lld)\n", e, n);
    printf("Private Key: (d: %lld, n: %lld)\n", d, n);
    
    long long int message;
    printf("Enter a message (numeric): ");
    scanf("%lld", &message);
    
    long long int encrypted_message = encrypt(message, e, n);
    long long int decrypted_message = decrypt(encrypted_message, d, n);
    
    printf("Original Message: %lld\n", message);
    printf("Encrypted Message: %lld\n", encrypted_message);
    printf("Decrypted Message: %lld\n", decrypted_message);
    
    return 0;
}