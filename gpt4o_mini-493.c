//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

// Function to print the hex representation of data
void print_hex(unsigned char *buf, int len) {
    for (int i = 0; i < len; ++i) {
        printf("%02x", buf[i]);
    }
    printf("\n");
}

// Function to encrypt the given plaintext using AES
void aes_encrypt(const unsigned char *key, const unsigned char *plaintext, unsigned char *ciphertext) {
    AES_KEY encryptKey;
    AES_set_encrypt_key(key, 128, &encryptKey);
    AES_encrypt(plaintext, ciphertext, &encryptKey);
}

// Function to decrypt the given ciphertext using AES
void aes_decrypt(const unsigned char *key, const unsigned char *ciphertext, unsigned char *plaintext) {
    AES_KEY decryptKey;
    AES_set_decrypt_key(key, 128, &decryptKey);
    AES_decrypt(ciphertext, plaintext, &decryptKey);
}

int main() {
    // Let's spread some joy with our encryption program!
    printf("Welcome to the Happy Encryption Program!\n");

    // Generate a random key
    unsigned char key[16];
    if (!RAND_bytes(key, sizeof(key))) {
        fprintf(stderr, "Error generating random key.\n");
        return 1;
    }

    // Get user input for plaintext
    char input[128];
    printf("Please enter some text to encrypt (max 127 characters): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove trailing newline

    // Pad the plaintext to be 16 bytes (for AES)
    unsigned char padded_input[16] = {0};
    strncpy((char *)padded_input, input, 16);

    // Now let's create a cheerful array for the ciphertext
    unsigned char ciphertext[16] = {0};
    aes_encrypt(key, padded_input, ciphertext);

    // Displaying the results
    printf("You've just encrypted your text!\n");
    printf("Plaintext: ");
    print_hex(padded_input, 16);
    printf("Ciphertext: ");
    print_hex(ciphertext, 16);
    printf("Key: ");
    print_hex(key, 16);

    // Now let's decrypt the ciphertext back to the original plaintext
    unsigned char decrypted[16] = {0};
    aes_decrypt(key, ciphertext, decrypted);
    
    // Show the user their original plaintext!
    printf("And here is your decrypted text (should match original): ");
    print_hex(decrypted, 16);

    // Ensure that our decryption is correct
    if (strncmp((char *)decrypted, (char *)padded_input, 16) == 0) {
        printf("Joyous occasion! Decryption successful!\n");
    } else {
        printf("Oh no! Something went wrong with decryption.\n");
    }

    printf("Thank you for using the Happy Encryption Program! Bye!\n");
    return 0;
}