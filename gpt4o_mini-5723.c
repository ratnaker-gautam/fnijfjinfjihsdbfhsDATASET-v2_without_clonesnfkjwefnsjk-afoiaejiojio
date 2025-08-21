//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to find GCD of a and b
long long int gcd(long long int a, long long int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to find modular inverse of a under modulo m
long long int mod_inverse(long long int a, long long int m) {
    a = a % m;
    for (long long int x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return 1;
}

// Function for power computation
long long int power(long long int base, long long int exp, long long int mod) {
    long long int res = 1;
    while (exp > 0) {
        if (exp % 2 == 1)
            res = (res * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return res;
}

// Function to check if a number is prime
int is_prime(long long int num) {
    if (num <= 1) return 0;
    for (long long int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

// Function to generate prime numbers
long long int generate_prime() {
    long long int prime;
    do {
        prime = rand() % 100 + 100; // Generate random number between 100 and 200
    } while (!is_prime(prime));
    return prime;
}

// Struct to hold RSA keys
typedef struct {
    long long int e;
    long long int d;
    long long int n;
} RSAKeys;

// Function to generate RSA keys
RSAKeys generate_keys() {
    RSAKeys keys;
    
    long long int p = generate_prime();
    long long int q = generate_prime();
    
    keys.n = p * q; // N = p * q
    long long int phi = (p - 1) * (q - 1); // φ(N)

    // Choose e
    keys.e = 3; // Smallest prime
    while (gcd(keys.e, phi) != 1) {
        keys.e++;
    }
    
    // Calculate d
    keys.d = mod_inverse(keys.e, phi); // d ≡ e^(-1) (mod φ(N))
    
    return keys;
}

// Function to encrypt the message
long long int encrypt(long long int plaintext, long long int e, long long int n) {
    return power(plaintext, e, n);
}

// Function to decrypt the message
long long int decrypt(long long int ciphertext, long long int d, long long int n) {
    return power(ciphertext, d, n);
}

// Main function
int main() {
    srand(time(NULL));
    RSAKeys keys = generate_keys();
    
    printf("----- RSA Public Key Generation -----\n");
    printf("Public Key (e, n): (%lld, %lld)\n", keys.e, keys.n);
    printf("Private Key (d): %lld\n", keys.d);
    
    long long int plaintext, ciphertext;

    while (1) {
        printf("\nChoose an action:\n");
        printf("1. Encrypt a message\n");
        printf("2. Decrypt a message\n");
        printf("3. Exit\n");
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter a number to encrypt (0 < plaintext < %lld): ", keys.n);
                scanf("%lld", &plaintext);
                if (plaintext < 0 || plaintext >= keys.n) {
                    printf("Invalid input! Please enter a number between 0 and %lld.\n", keys.n - 1);
                    break;
                }
                ciphertext = encrypt(plaintext, keys.e, keys.n);
                printf("Encrypted message: %lld\n", ciphertext);
                break;

            case 2:
                printf("Enter a number to decrypt (ciphertext): ");
                scanf("%lld", &ciphertext);
                plaintext = decrypt(ciphertext, keys.d, keys.n);
                printf("Decrypted message: %lld\n", plaintext);
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice! Please select from the given options.\n");
        }
    }
    return 0;
}