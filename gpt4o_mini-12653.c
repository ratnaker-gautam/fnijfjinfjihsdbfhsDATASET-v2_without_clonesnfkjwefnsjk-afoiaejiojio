//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Constants for the simple XOR-based encryption
#define KEY "POSTAPOCALYPTICKEY"

// Function to XOR encrypt and decrypt a string
void xor_encrypt_decrypt(char *input, char *output, const char *key) {
    size_t key_length = strlen(key);
    for (size_t i = 0; i < strlen(input); i++) {
        output[i] = input[i] ^ key[i % key_length];
    }
    output[strlen(input)] = '\0'; // Null-terminate the output string
}

// Function to print a message in the desolate world
void print_message(const char *message) {
    printf("Out in the wasteland, we found a message: %s\n", message);
}

int main() {
    // Represents the data that needs to be encrypted
    char original_message[256];
    char encrypted_message[256];
    char decrypted_message[256];

    // In the dust of a shattered world, a survivor whispers the secret
    printf("Enter the message (up to 255 characters) to encrypt in this post-apocalyptic world:\n");
    fgets(original_message, sizeof(original_message), stdin);
    original_message[strcspn(original_message, "\n")] = 0; // Remove newline character

    // Encrypt the message
    xor_encrypt_decrypt(original_message, encrypted_message, KEY);
    print_message(encrypted_message);

    // Decrypt the message to reveal the secret
    xor_encrypt_decrypt(encrypted_message, decrypted_message, KEY);
    print_message(decrypted_message);

    // Inform about the state of the world
    printf("The unencrypted message survives: '%s'\n", decrypted_message);
    printf("In these desolate lands, trust is hard to find. Protect your words!\n");
    
    // A farewell from the survivors
    printf("Stay vigilant, wanderer. Encryption keeps your secrets safe from raiders.\n");

    return 0;
}