//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define KEY_LENGTH 16 // Length of the key (128 bits)
#define BLOCK_SIZE 16 // Size of each block in bytes
#define MAX_MESSAGE_LENGTH 256

// Function to generate a simple key (For demonstration purposes)
void generate_key(uint8_t *key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = (uint8_t)(rand() % 256);
    }
}

// Function to perform simple XOR encryption
void encrypt(const uint8_t *plaintext, uint8_t *ciphertext, const uint8_t *key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = plaintext[i] ^ key[i];
    }
}

// Function to perform simple XOR decryption
void decrypt(const uint8_t *ciphertext, uint8_t *plaintext, const uint8_t *key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = ciphertext[i] ^ key[i];
    }
}

// Function to pad the message to make it a multiple of BLOCK_SIZE
void pad_message(const char *message, uint8_t *padded_message, size_t *padded_length) {
    size_t msg_length = strlen(message);
    *padded_length = ((msg_length / BLOCK_SIZE) + 1) * BLOCK_SIZE; // next multiple of BLOCK_SIZE
    memset(padded_message, 0, *padded_length);
    memcpy(padded_message, message, msg_length);
}

// Function to print byte arrays
void print_bytes(const uint8_t *bytes, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x", bytes[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed for random key generation

    uint8_t key[KEY_LENGTH];
    generate_key(key);

    char message[MAX_MESSAGE_LENGTH];
    printf("Enter the message to encrypt (max %d characters): ", MAX_MESSAGE_LENGTH - 1);
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = 0; // Remove trailing newline

    size_t padded_length;
    uint8_t padded_message[MAX_MESSAGE_LENGTH] = {0};
    pad_message(message, padded_message, &padded_length);

    uint8_t ciphertext[BLOCK_SIZE] = {0};
    uint8_t decrypted_message[BLOCK_SIZE] = {0};

    printf("Original message: %s\n", message);
    
    // Encrypting the padded message
    encrypt(padded_message, ciphertext, key);
    printf("Encrypted message (hex): ");
    print_bytes(ciphertext, BLOCK_SIZE);
    
    // Decrypting the ciphertext
    decrypt(ciphertext, decrypted_message, key);
    printf("Decrypted message: ");
    print_bytes(decrypted_message, BLOCK_SIZE);
    
    // Printing the decrypted text based on padding
    printf("Decrypted text after unpadding: ");
    for (size_t i = 0; i < BLOCK_SIZE; i++) {
        if (decrypted_message[i] == 0) {
            break; // Stop print at null terminator
        }
        putchar(decrypted_message[i]);
    }
    putchar('\n');
    
    printf("Encryption key (hex): ");
    print_bytes(key, KEY_LENGTH);

    return 0;
}