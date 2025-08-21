//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a function to perform the encryption
void encrypt(char *plaintext, char *key) {
    int len = strlen(plaintext);
    int key_len = strlen(key);
    
    // Shift each character in the plaintext based on the key
    for (int i = 0; i < len; i++) {
        plaintext[i] = plaintext[i] + key_len - 'A'; // Shift by 26 for each character in the key
    }
}

// Define a function to decrypt the encrypted text
void decrypt(char *ciphertext, char *key) {
    int len = strlen(ciphertext);
    int key_len = strlen(key);
    
    // Shift each character in the ciphertext based on the key
    for (int i = 0; i < len; i++) {
        ciphertext[i] = ciphertext[i] - key_len - 'A'; // Shift by 26 for each character in the key
    }
}

int main() {
    // Get the plaintext from the user
    printf("Enter the plaintext: ");
    char plaintext[100];
    fgets(plaintext, 100, stdin);
    
    // Get the encryption key from the user
    printf("Enter the encryption key: ");
    char key[100];
    fgets(key, 100, stdin);
    
    // Encrypt the plaintext using the key
    encrypt(plaintext, key);
    
    // Print the encrypted text
    printf("Encrypted text: %s\n", plaintext);
    
    // Decrypt the encrypted text using the key
    decrypt(plaintext, key);
    
    // Print the decrypted text
    printf("Decrypted text: %s\n", plaintext);
    
    return 0;
}