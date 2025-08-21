//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to generate a random key for encryption
char* generate_key(int length) {
    static char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    char* key = malloc(length + 1);
    
    if (key) {
        for (int n = 0; n < length; n++) {
            int key_index = rand() % (sizeof(charset) - 1);
            key[n] = charset[key_index];
        }
        key[length] = '\0';
    }
    return key;
}

// Function for encrypting a message using XOR cipher
void encrypt(const char* message, const char* key, char* encrypted_message) {
    size_t message_length = strlen(message);
    size_t key_length = strlen(key);

    // Encrypt the message
    for (size_t i = 0; i < message_length; i++) {
        encrypted_message[i] = message[i] ^ key[i % key_length];
    }
    encrypted_message[message_length] = '\0'; // Null-terminate the encrypted message
}

// Function for decrypting a message using XOR cipher
void decrypt(const char* encrypted_message, const char* key, char* decrypted_message) {
    size_t message_length = strlen(encrypted_message);
    size_t key_length = strlen(key);

    // Decrypt the message
    for (size_t i = 0; i < message_length; i++) {
        decrypted_message[i] = encrypted_message[i] ^ key[i % key_length];
    }
    decrypted_message[message_length] = '\0'; // Null-terminate the decrypted message
}

// Function to print a romantic message
void print_romantic_message() {
    printf("In the world of secrets and shadows,\n");
    printf("Our love is the key that breaks all barriers.\n");
    printf("Let us encrypt our whispers,\n");
    printf("With promises that linger like twilight.\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    print_romantic_message();

    const char* message = "My love for you is infinite and eternal.";
    int key_length = 16; // Length of the key for encryption

    // Generate a random key
    char* key = generate_key(key_length);
    if (key == NULL) {
        fprintf(stderr, "Failed to generate encryption key.\n");
        return 1;
    }

    // Print the original message and generated key
    printf("\nOriginal Message: %s\n", message);
    printf("Generated Key: %s\n", key);

    // Encrypt the message
    char* encrypted_message = malloc(strlen(message) + 1);
    if (encrypted_message == NULL) {
        fprintf(stderr, "Failed to allocate memory for encrypted message.\n");
        free(key);
        return 1;
    }
    encrypt(message, key, encrypted_message);
    printf("Encrypted Message: %s\n", encrypted_message);

    // Decrypt the message
    char* decrypted_message = malloc(strlen(encrypted_message) + 1);
    if (decrypted_message == NULL) {
        fprintf(stderr, "Failed to allocate memory for decrypted message.\n");
        free(key);
        free(encrypted_message);
        return 1;
    }
    decrypt(encrypted_message, key, decrypted_message);
    printf("Decrypted Message: %s\n", decrypted_message);

    // Clean up
    free(key);
    free(encrypted_message);
    free(decrypted_message);

    printf("\nOur love, like an encrypted message,\n");
    printf("Can only be deciphered by our hearts.\n");
    return 0;
}