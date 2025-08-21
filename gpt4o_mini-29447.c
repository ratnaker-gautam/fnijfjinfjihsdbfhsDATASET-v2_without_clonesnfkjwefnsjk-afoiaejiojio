//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 2048
#define E_VALUE 65537
#define MAX_TEXT_LENGTH 256

// Function to generate a pair of public and private keys
void generate_keys(long long *n, long long *e, long long *d) {
    long long p = 61; // A small prime for the sake of the example
    long long q = 53; // Another small prime
    long long phi = (p - 1) * (q - 1);
    
    *n = p * q;
    *e = E_VALUE;
    
    // Calculate d using Extended Euclidean Algorithm
    long long k = 1;
    while (1) {
        long long temp = (k * phi + 1);
        if (temp % *e == 0) {
            *d = temp / *e;
            break;
        }
        k++;
    }
}

// Function to perform modular exponentiation
long long modular_exponentiation(long long base, long long exp, long long mod) {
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

// Function to encrypt the text using public key
long long encrypt(long long plaintext, long long n, long long e) {
    return modular_exponentiation(plaintext, e, n);
}

// Function to decrypt the text using private key
long long decrypt(long long ciphertext, long long n, long long d) {
    return modular_exponentiation(ciphertext, d, n);
}

// Function to convert string to numeric representation
long long text_to_number(const char *text) {
    long long result = 0;
    for (int i = 0; i < strlen(text); i++) {
        result = result * 256 + text[i]; // Base 256 for ASCII
    }
    return result;
}

// Function to convert numeric representation to string
void number_to_text(long long number, char *text) {
    int index = 0;
    while (number > 0) {
        text[index++] = (char)(number % 256);
        number /= 256;
    }
    text[index] = '\0';
    strrev(text); // Reverse the text back to original order
}

// Function to reverse a string
void strrev(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

int main() {
    long long n, e, d;
    generate_keys(&n, &e, &d);

    printf("Public Key: (n: %lld, e: %lld)\n", n, e);
    printf("Private Key: (n: %lld, d: %lld)\n", n, d);
    
    char original_text[MAX_TEXT_LENGTH];
    
    printf("Enter a text to encrypt (max %d characters): ", MAX_TEXT_LENGTH - 1);
    fgets(original_text, sizeof(original_text), stdin);
    original_text[strcspn(original_text, "\n")] = 0;  // Remove newline character

    long long plaintext = text_to_number(original_text);
    long long ciphertext = encrypt(plaintext, n, e);
    
    printf("Encrypted (ciphertext): %lld\n", ciphertext);
    
    long long decrypted_plaintext = decrypt(ciphertext, n, d);
    
    char decrypted_text[MAX_TEXT_LENGTH];
    number_to_text(decrypted_plaintext, decrypted_text);
    
    printf("Decrypted text: %s\n", decrypted_text);
    
    return 0;
}