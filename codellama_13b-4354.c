//Code Llama-13B DATASET v1.0 Category: Modern Encryption ; Style: Claude Shannon
// Modern Encryption Program in Claude Shannon Style
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to encrypt a message using Shannon's algorithm
void encrypt(char* message, char* key) {
    // Convert the message and key to integers
    int m = atoi(message);
    int k = atoi(key);

    // Apply the encryption formula
    int c = (m + k) % 256;

    // Convert the encrypted integer back to a character
    char encrypted = c + 'A';

    // Print the encrypted message
    printf("%c", encrypted);
}

// Function to decrypt a message using Shannon's algorithm
void decrypt(char* ciphertext, char* key) {
    // Convert the ciphertext and key to integers
    int c = atoi(ciphertext);
    int k = atoi(key);

    // Apply the decryption formula
    int m = (c - k) % 256;

    // Convert the decrypted integer back to a character
    char decrypted = m + 'A';

    // Print the decrypted message
    printf("%c", decrypted);
}

// Driver code to test the encryption and decryption functions
int main() {
    // Initialize the message and key
    char message[] = "Hello, World!";
    char key[] = "password";

    // Encrypt the message using the key
    encrypt(message, key);

    // Decrypt the message using the key
    decrypt(message, key);

    return 0;
}