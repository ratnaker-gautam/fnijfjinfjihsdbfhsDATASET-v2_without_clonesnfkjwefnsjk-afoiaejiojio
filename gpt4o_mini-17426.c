//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MSG_SIZE 1024
#define KEY_SIZE 256

void generate_key(char *key) {
    for (int i = 0; i < KEY_SIZE; ++i) {
        key[i] = (char)(rand() % 256); // Generate random byte
    }
}

void encrypt(char *msg, char *key, char *output) {
    int msg_len = strlen(msg);
    for (int i = 0; i < msg_len; ++i) {
        output[i] = msg[i] ^ key[i % KEY_SIZE]; // XOR Encryption
    }
    output[msg_len] = '\0'; // Null-terminate the encrypted message
}

void decrypt(char *encrypted_msg, char *key, char *output) {
    int msg_len = strlen(encrypted_msg);
    for (int i = 0; i < msg_len; ++i) {
        output[i] = encrypted_msg[i] ^ key[i % KEY_SIZE]; // XOR Decryption
    }
    output[msg_len] = '\0'; // Null-terminate the decrypted message
}

void get_user_input(char *input, int size) {
    printf("Enter a message to encrypt: ");
    fgets(input, size, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

void display_result(const char *msg, const char *title) {
    printf("%s: %s\n", title, msg);
}

int main() {
    srand((unsigned int)time(NULL)); // Seed for randomness

    char message[MAX_MSG_SIZE];
    char key[KEY_SIZE];
    char encrypted_message[MAX_MSG_SIZE];
    char decrypted_message[MAX_MSG_SIZE];

    // Get user input
    get_user_input(message, MAX_MSG_SIZE);

    // Generate a random encryption key
    generate_key(key);

    // Encrypt the message
    encrypt(message, key, encrypted_message);

    // Display the results
    display_result(encrypted_message, "Encrypted Message");

    // Decrypt the message
    decrypt(encrypted_message, key, decrypted_message);

    // Display the decrypted message
    display_result(decrypted_message, "Decrypted Message");

    // Optionally show the key in hexadecimal format 
    printf("Generated Key (Hex): ");
    for (int i = 0; i < KEY_SIZE; ++i) {
        printf("%02x", (unsigned char)key[i]);
    }
    printf("\n");

    return 0;
}