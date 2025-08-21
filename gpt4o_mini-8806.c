//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the greatest common divisor
int gcd(int a, int b) {
    return (b == 0) ? a : gcd(b, a % b);
}

// Function to generate a public/private key pair
void generate_keys(int *e, int *d, int *n) {
    int p = 61; // A prime number
    int q = 53; // Another prime number
    *n = p * q; // n is the modulus for the public key

    int phi = (p - 1) * (q - 1); // Euler's Totient Function

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    for (*e = 2; *e < phi; (*e)++) {
        if (gcd(*e, phi) == 1) {
            break;
        }
    }

    // Calculate d such that (d * e) % phi = 1
    for (*d = 1; *d < phi; (*d)++) {
        if ((*d * *e) % phi == 1) {
            break;
        }
    }
}

// Function to encrypt the plaintext using RSA
long long encrypt(long long plaintext, int e, int n) {
    long long cipher = 1;
    for (int i = 0; i < e; i++) {
        cipher = (cipher * plaintext) % n;
    }
    return cipher;
}

// Function to decrypt the ciphertext using RSA
long long decrypt(long long ciphertext, int d, int n) {
    long long plaintext = 1;
    for (int i = 0; i < d; i++) {
        plaintext = (plaintext * ciphertext) % n;
    }
    return plaintext;
}

// Function to convert text to numerical equivalent
void text_to_num(const char *text, long long *num) {
    *num = 0;
    for (size_t i = 0; i < strlen(text); i++) {
        *num = *num * 256 + (unsigned char)text[i]; // Base 256 representation
    }
}

// Function to convert numerical equivalent back to text
void num_to_text(long long num, char *text, size_t length) {
    for (ssize_t i = length - 1; i >= 0; i--) {
        text[i] = (num % 256); // Extract last byte
        num /= 256; // Reduce the number
    }
    text[length] = '\0'; // Null-terminate the string
}

// Main function to demonstrate RSA encryption and decryption
int main() {
    int e, d, n;
    generate_keys(&e, &d, &n);

    const char *original_text = "Hello, RSA Encryption!";
    long long plaintext_num;
    text_to_num(original_text, &plaintext_num);
    
    printf("Original Text: %s\n", original_text);
    printf("Numerical Equivalent: %lld\n", plaintext_num);
    
    long long ciphertext = encrypt(plaintext_num, e, n);
    printf("Ciphertext: %lld\n", ciphertext);
    
    long long decrypted_num = decrypt(ciphertext, d, n);
    
    char decrypted_text[256];
    num_to_text(decrypted_num, decrypted_text, strlen(original_text));
    
    printf("Decrypted Text: %s\n", decrypted_text);
    
    return 0;
}