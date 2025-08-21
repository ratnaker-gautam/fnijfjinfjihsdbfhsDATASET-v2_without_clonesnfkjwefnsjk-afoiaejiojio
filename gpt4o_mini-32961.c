//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to compute gcd of two numbers
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to find modular inverse of a with respect to m
int mod_inverse(int a, int m) {
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Inverse doesn't exist
}

// Function to perform modular exponentiation
long long mod_exp(long long base, int exp, int mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) // If exp is odd
            result = (result * base) % mod;
        exp = exp >> 1; // exp = exp / 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate prime numbers
int is_prime(int num) {
    if (num <= 1) return 0;
    if (num <= 3) return 1;
    if (num % 2 == 0 || num % 3 == 0) return 0;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to generate RSA key pair
void generate_keypair(int *e, int *d, int *n) {
    int p = 61; // Usually should be generated randomly
    int q = 53; // Should be a different prime number

    *n = p * q; // n = p * q
    int phi = (p - 1) * (q - 1); // φ(n)

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    for (*e = 2; *e < phi; (*e)++) {
        if (gcd(*e, phi) == 1) break;
    }

    // Compute d to satisfy d * e ≡ 1 (mod φ(n))
    *d = mod_inverse(*e, phi);
}

// Function to encrypt a plaintext message using public key
long long encrypt(int e, int n, int msg) {
    return mod_exp(msg, e, n); // c = m^e mod n
}

// Function to decrypt ciphertext using private key
long long decrypt(int d, int n, long long ciphertext) {
    return mod_exp(ciphertext, d, n); // m = c^d mod n
}

int main() {
    int e, d, n;
    generate_keypair(&e, &d, &n);

    printf("Generated RSA Key Pair:\n");
    printf("Public Key: (e = %d, n = %d)\n", e, n);
    printf("Private Key: (d = %d)\n", d);

    int msg;
    printf("Enter a number to encrypt (0 to 255): ");
    scanf("%d", &msg);
    
    // Ensure the message is in the valid range
    if (msg < 0 || msg > 255) {
        printf("Message out of range. Please enter a number between 0 and 255.\n");
        return 1;
    }
    
    // Encrypt the message
    long long encrypted_msg = encrypt(e, n, msg);
    printf("Encrypted message: %lld\n", encrypted_msg);

    // Decrypt the message
    long long decrypted_msg = decrypt(d, n, encrypted_msg);
    printf("Decrypted message: %lld\n", decrypted_msg);

    if (decrypted_msg == msg) {
        printf("Success! The decrypted message matches the original message.\n");
    } else {
        printf("Error! The decrypted message does not match the original message.\n");
    }

    return 0;
}