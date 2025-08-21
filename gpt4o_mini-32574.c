//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function to calculate GCD (Greatest Common Divisor)
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to perform modular exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Function to generate keys
void generate_keys(int *e, int *d, int *n) {
    int p = 61; // First prime
    int q = 53; // Second prime
    *n = p * q; // Calculate n
    int phi = (p - 1) * (q - 1); // Calculate phi(n)

    // Finding e
    for (*e = 2; *e < phi; (*e)++) {
        if (gcd(*e, phi) == 1) break;
    }

    // Finding d
    for (*d = 1; ; (*d)++) {
        if (((*e) * (*d)) % phi == 1) break;
    }
}

// Encrypt plaintext with public key
long long encrypt(long long plaintext, int e, int n) {
    return mod_exp(plaintext, e, n);
}

// Decrypt ciphertext with private key
long long decrypt(long long ciphertext, int d, int n) {
    return mod_exp(ciphertext, d, n);
}

void narrate(const char* message) {
    printf("Holmes pondered for a moment: \"%s\"\n", message);
}

int main() {
    int e, d, n;

    // Key Generation
    narrate("To reveal the identity behind this message, we must first generate our keys.");
    generate_keys(&e, &d, &n);

    narrate("Keys have been generated. Here are the particulars:");
    printf("Public Key: (e = %d, n = %d)\n", e, n);
    printf("Private Key: (d = %d)\n", d);

    // Message to encrypt
    long long plaintext;
    narrate("Now, we shall encode the message intended for Watson.");
    printf("Enter a message as an integer (e.g., ASCII value sum): ");
    scanf("%lld", &plaintext);

    // Encryption
    long long ciphertext = encrypt(plaintext, e, n);
    narrate("The darkness of deceit has been lifted; the message is now encrypted.");
    printf("Encrypted Message: %lld\n", ciphertext);

    // Decryption
    long long decrypted_text = decrypt(ciphertext, d, n);
    narrate("Let us reveal what lies beneath the cipher.");
    printf("Decrypted Message: %lld\n", decrypted_text);

    if (decrypted_text == plaintext) {
        narrate("Elementary, my dear Watson! The message has been successfully restored!");
    } else {
        narrate("Alas, it appears something went awry in our calculations.");
    }

    return 0;
}