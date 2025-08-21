//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 128
#define MAX_INPUT_SIZE 512

void generateKey(char *key, int size) {
    for (int i = 0; i < size; i++) {
        key[i] = (rand() % 95) + 32; // Generate printable ASCII characters
    }
    key[size] = '\0'; // Null-terminate the key
}

void encrypt(const char *plainText, const char *key, char *cipherText) {
    for (int i = 0; i < strlen(plainText); i++) {
        cipherText[i] = plainText[i] ^ key[i % KEY_SIZE]; // XOR encryption
    }
    cipherText[strlen(plainText)] = '\0'; // Null-terminate the ciphertext
}

void decrypt(const char *cipherText, const char *key, char *plainText) {
    for (int i = 0; i < strlen(cipherText); i++) {
        plainText[i] = cipherText[i] ^ key[i % KEY_SIZE]; // XOR decryption
    }
    plainText[strlen(cipherText)] = '\0'; // Null-terminate the plaintext
}

void printBinary(const unsigned char byte) {
    for (int i = 7; i >= 0; i--) {
        putchar((byte & (1 << i)) ? '1' : '0');
    }
}

void printHex(const unsigned char byte) {
    printf("%02X", byte);
}

int main() {
    srand(time(0)); // Seed the random number generator
    char key[KEY_SIZE + 1];
    
    // Generate a new encryption key
    generateKey(key, KEY_SIZE);
    
    char input[MAX_INPUT_SIZE];
    printf("=== Cyberpunk Encryption Console ===\n");
    printf("Enter the text to encrypt (max %d characters): ", MAX_INPUT_SIZE);
    fgets(input, MAX_INPUT_SIZE, stdin);
    
    // Remove newline character from fgets
    input[strcspn(input, "\n")] = '\0'; 

    // Prepare buffers for encryption and decryption
    char cipherText[MAX_INPUT_SIZE];
    char decryptedText[MAX_INPUT_SIZE];
    
    // Encrypt the input text
    encrypt(input, key, cipherText);
    
    // Display the cipher text in binary and hex formats
    printf("\nEncrypted Output:\n");
    printf("As String: %s\n", cipherText);
    printf("As Binary: ");
    for (int i = 0; i < strlen(cipherText); i++) {
        printBinary(cipherText[i]);
        putchar(' ');
    }
    printf("\nAs Hex: ");
    for (int i = 0; i < strlen(cipherText); i++) {
        printHex(cipherText[i]);
    }
    printf("\n\n");
    
    // Decrypt the cipher text
    decrypt(cipherText, key, decryptedText);
    
    // Display the decrypted text
    printf("Decrypted Output:\n");
    printf("%s\n", decryptedText);
    
    // Display the key
    printf("Encryption Key: ");
    for (int i = 0; i < KEY_SIZE; i++) {
        putchar(key[i]);
    }
    printf("\n===================================\n");

    return 0;
}