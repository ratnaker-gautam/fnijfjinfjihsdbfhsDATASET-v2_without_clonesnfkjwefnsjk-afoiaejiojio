//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 32
#define MAX_MSG_SIZE 1024

// Function to generate a random key of specified size
void generate_key(char* key, int size) {
    for (int i = 0; i < size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[size] = '\0';
}

// Function to encrypt a message using the given key
void encrypt_message(char* message, char* key) {
    int message_len = strlen(message);
    int key_len = strlen(key);
    char encrypted_message[MAX_MSG_SIZE];
    int encrypted_message_len = 0;

    for (int i = 0; i < message_len; i++) {
        int key_idx = (i % key_len) % 26;
        int message_idx = (int)message[i] - 'a';
        encrypted_message[encrypted_message_len++] = (char)(((message_idx + key_idx) % 26) + 'a');
    }

    encrypted_message[encrypted_message_len] = '\0';
    printf("Encrypted message: %s\n", encrypted_message);
}

// Function to decrypt an encrypted message using the given key
void decrypt_message(char* encrypted_message, char* key) {
    int encrypted_message_len = strlen(encrypted_message);
    char decrypted_message[MAX_MSG_SIZE];
    int decrypted_message_len = 0;

    for (int i = 0; i < encrypted_message_len; i++) {
        int key_idx = (i % strlen(key)) % 26;
        int encrypted_idx = (int)encrypted_message[i] - 'a';
        int decrypted_idx = (encrypted_idx - key_idx + 26) % 26;
        decrypted_message[decrypted_message_len++] = (char)decrypted_idx + 'a';
    }

    decrypted_message[decrypted_message_len] = '\0';
    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    srand(time(NULL));

    // Generate a random key
    char key[MAX_KEY_SIZE];
    generate_key(key, rand() % MAX_KEY_SIZE + 1);

    // Get the message to encrypt/decrypt from user
    char message[MAX_MSG_SIZE];
    printf("Enter message to encrypt/decrypt: ");
    fgets(message, MAX_MSG_SIZE, stdin);
    message[strcspn(message, "\n")] = '\0';

    // Encrypt the message using the key
    encrypt_message(message, key);

    // Decrypt the encrypted message using the same key
    decrypt_message(message, key);

    return 0;
}