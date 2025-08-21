//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to generate a random prime number
int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int generate_prime(int lower, int upper) {
    int prime;
    while (1) {
        prime = (rand() % (upper - lower + 1)) + lower;
        if (is_prime(prime)) {
            return prime;
        }
    }
}

// Function to calculate the modular inverse
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

int mod_inverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return -1;
}

// Function to compute power with modular
long long power(long long x, unsigned long long y, int p) {
    long long res = 1; 
    x = x % p;  
    if (x == 0) return 0; 
    while (y > 0) {
        if (y & 1) res = (res * x) % p;  
        y = y >> 1; 
        x = (x * x) % p; 
    }
    return res;
}

// Function to generate public and private keys
void generate_keys(int *e, int *d, int *n) {
    int p = generate_prime(10, 50);
    int q = generate_prime(10, 50);
    *n = p * q;
    int phi = (p - 1) * (q - 1);
    
    // Choose e such that 1 < e < phi and e is coprime to phi
    *e = 3;
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }
    
    // Calculate d, the multiplicative inverse of e mod phi
    *d = mod_inverse(*e, phi);
}

// Function to encrypt plain text
long long encrypt(long long message, int e, int n) {
    return power(message, e, n);
}

// Function to decrypt cipher text
long long decrypt(long long cipher, int d, int n) {
    return power(cipher, d, n);
}

int main() {
    int e, d, n;
    
    // Seed random number generator
    srand(time(NULL));
    
    printf("Generating RSA keys...\n");
    generate_keys(&e, &d, &n);
    
    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d, n: %d)\n", d, n);
    
    long long message;
    printf("Enter a message (integer) to encrypt: ");
    scanf("%lld", &message);
    
    long long cipher = encrypt(message, e, n);
    printf("Encrypted Message: %lld\n", cipher);
    
    long long decrypted_message = decrypt(cipher, d, n);
    printf("Decrypted Message: %lld\n", decrypted_message);
    
    if (message == decrypted_message) {
        printf("Success! The original and decrypted messages match.\n");
    } else {
        printf("Oh no! Something went wrong - the messages do not match.\n");
    }
    
    return 0;
}