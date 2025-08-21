//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_LEN 256
#define MAX_MSG_LEN 1024

void generate_key(char *key, int length);
void encrypt(const char *message, const char *key, char *encrypted);
void decrypt(const char *encrypted, const char *key, char *decrypted);

int main() {
    srand(time(NULL));

    char key[MAX_KEY_LEN];
    char message[MAX_MSG_LEN];
    char encrypted[MAX_MSG_LEN];
    char decrypted[MAX_MSG_LEN];

    // Generate a random key
    generate_key(key, MAX_KEY_LEN - 1);
    key[MAX_KEY_LEN - 1] = '\0';  // Ensure null termination

    printf("Enter a message to encrypt (max length %d):\n", MAX_MSG_LEN - 1);
    fgets(message, MAX_MSG_LEN, stdin);
    message[strcspn(message, "\n")] = 0;  // Remove the newline character

    // Encrypting the message
    encrypt(message, key, encrypted);
    printf("Encrypted message: %s\n", encrypted);

    // Decrypting the message
    decrypt(encrypted, key, decrypted);
    printf("Decrypted message: %s\n", decrypted);

    // Display the key only for the purpose of this puzzle
    printf("Encryption Key: %s\n", key);
    
    return 0;
}

void generate_key(char *key, int length) {
    for (int i = 0; i < length; i++) {
        int random_char = rand() % 95 + 32; // Generate a random printable ASCII character
        key[i] = (char)random_char;
    }
}

void encrypt(const char *message, const char *key, char *encrypted) {
    int msg_len = strlen(message);
    int key_len = strlen(key);
    
    for (int i = 0; i < msg_len; i++) {
        encrypted[i] = message[i] ^ key[i % key_len]; // XOR operation for encryption
    }
    encrypted[msg_len] = '\0';  // Null terminate the encrypted string
}

void decrypt(const char *encrypted, const char *key, char *decrypted) {
    int enc_len = strlen(encrypted);
    int key_len = strlen(key);
    
    for (int i = 0; i < enc_len; i++) {
        decrypted[i] = encrypted[i] ^ key[i % key_len]; // XOR operation for decryption
    }
    decrypted[enc_len] = '\0';  // Null terminate the decrypted string
}