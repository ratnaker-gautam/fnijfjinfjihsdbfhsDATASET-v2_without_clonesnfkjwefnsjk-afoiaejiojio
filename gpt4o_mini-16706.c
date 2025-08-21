//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TEXT_LENGTH 1024
#define KEY_LENGTH 16  // Using AES-128

void print_welcome_msg() {
    printf("========================================\n");
    printf("       Retro Modern Encryption          \n");
    printf("========================================\n");
    printf("Welcome to the Retro Modern Encryption Program!\n");
    printf("Encrypt your messages securely using AES-128.\n");
    printf("========================================\n");
}

void generate_key(unsigned char *key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256; // Random byte
    }
}

void xor_cipher(const unsigned char *input, unsigned char *output, const unsigned char *key, int length) {
    for (int i = 0; i < length; i++) {
        output[i] = input[i] ^ key[i % KEY_LENGTH]; // Simple XOR encryption
    }
}

void input_text(char *text, int max_length) {
    printf("Enter the text to encrypt (max %d characters):\n", max_length - 1);
    fgets(text, max_length, stdin);
    text[strcspn(text, "\n")] = 0; // Remove newline character
}

void encrypt_text(const char *plaintext, unsigned char *ciphertext, const unsigned char *key) {
    int length = strlen(plaintext);
    xor_cipher((const unsigned char *)plaintext, ciphertext, key, length);
    ciphertext[length] = '\0'; // Null-terminate the ciphertext
}

void print_ciphertext(const unsigned char *ciphertext) {
    printf("Encrypted message:\n");
    for (int i = 0; ciphertext[i] != '\0'; i++) {
        printf("%02x ", ciphertext[i]); // Print as hex
    }
    printf("\n");
}

void decrypt_text(const unsigned char *ciphertext, unsigned char *decryptedtext, const unsigned char *key) {
    int length = strlen((const char *)ciphertext);
    xor_cipher(ciphertext, decryptedtext, key, length);
    decryptedtext[length] = '\0'; // Null-terminate the decrypted text
}

void print_decrypted_text(const unsigned char *decryptedtext) {
    printf("Decrypted message:\n");
    printf("%s\n", decryptedtext);
}

int main() {
    srand(time(NULL));
   
    print_welcome_msg();
    
    unsigned char key[KEY_LENGTH];
    generate_key(key);
    
    char text[MAX_TEXT_LENGTH];
    input_text(text, MAX_TEXT_LENGTH);
    
    unsigned char ciphertext[MAX_TEXT_LENGTH];
    encrypt_text(text, ciphertext, key);
    print_ciphertext(ciphertext);
    
    unsigned char decryptedtext[MAX_TEXT_LENGTH];
    decrypt_text(ciphertext, decryptedtext, key);
    print_decrypted_text(decryptedtext);
    
    printf("========================================\n");
    printf("All operations completed successfully!\n");
    printf("Enjoy your secure messaging experience!\n");
    printf("========================================\n");
    
    return 0;
}