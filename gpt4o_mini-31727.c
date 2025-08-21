//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16 // AES requires key sizes of 16, 24, or 32 bytes
#define BUFFER_SIZE 256

void generate_key(unsigned char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256; // Random values for key
    }
}

void print_hex(const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

// A simple XOR cipher for demonstration purposes
void xor_encrypt_decrypt(const unsigned char *input, unsigned char *output, const unsigned char *key, size_t length) {
    for (size_t i = 0; i < length; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE]; // XORing each byte
    }
}

// Function to read input from the user
void read_input(char *buffer) {
    printf("Enter the text to encrypt (max %d characters): ", BUFFER_SIZE);
    fgets(buffer, BUFFER_SIZE, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

// Main program function
int main() {
    unsigned char key[KEY_SIZE];
    unsigned char input[BUFFER_SIZE];
    unsigned char encrypted[BUFFER_SIZE];
    unsigned char decrypted[BUFFER_SIZE];

    // Seed random number generation
    srand((unsigned int)time(NULL)); 
    generate_key(key);

    printf("Generated Key (hex): ");
    print_hex(key, KEY_SIZE);

    // Read user input
    read_input(input);
    size_t input_length = strlen(input);

    // Encrypt the user input
    xor_encrypt_decrypt((unsigned char *)input, encrypted, key, input_length);
    printf("Encrypted Output (hex): ");
    print_hex(encrypted, input_length);

    // Decrypt the encrypted output to verify
    xor_encrypt_decrypt(encrypted, decrypted, key, input_length);
    decrypted[input_length] = '\0'; // Null-terminate the decrypted string

    printf("Decrypted Output (text): %s\n", decrypted);

    return 0;
}