//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define MAX_USERS 5
#define MAX_MSG_LENGTH 256

// Function to encrypt a message using XOR cipher
void encrypt_message(const char *message, const char *key, char *encrypted) {
    size_t msg_len = strlen(message);
    size_t key_len = strlen(key);
    for (size_t i = 0; i < msg_len; i++) {
        encrypted[i] = message[i] ^ key[i % key_len];
    }
    encrypted[msg_len] = '\0'; // Null-terminate the encrypted string
}

// Function to decrypt a message using XOR cipher
void decrypt_message(const char *encrypted, const char *key, char *decrypted) {
    size_t msg_len = strlen(encrypted);
    size_t key_len = strlen(key);
    for (size_t i = 0; i < msg_len; i++) {
        decrypted[i] = encrypted[i] ^ key[i % key_len];
    }
    decrypted[msg_len] = '\0'; // Null-terminate the decrypted string
}

// Function to simulate sending and receiving messages among users
void simulate_chat() {
    const char *users[MAX_USERS] = {"Alice", "Bob", "Charlie", "David", "Eve"};
    const char *key = "secret"; // Simple encryption key
    char message[MAX_MSG_LENGTH];
    char encrypted_msg[MAX_MSG_LENGTH];
    char decrypted_msg[MAX_MSG_LENGTH];

    printf("=== Multiplayer Chat Simulation ===\n");

    // Simulate chat for multiple users
    for (int i = 0; i < MAX_USERS; i++) {
        printf("\n[%s]: Enter a message to send: ", users[i]);
        fgets(message, MAX_MSG_LENGTH, stdin);
        message[strcspn(message, "\n")] = 0; // Remove trailing newline

        // Encrypt the message
        encrypt_message(message, key, encrypted_msg);
        printf("[%s] sends an encrypted message: %s\n", users[i], encrypted_msg);

        // Simulate receiving the message
        printf("[%s] received the encrypted message: %s\n", users[i], encrypted_msg);

        // Decrypt the received message
        decrypt_message(encrypted_msg, key, decrypted_msg);
        printf("[%s] decrypted the message: %s\n", users[i], decrypted_msg);
    }

    printf("\n=== End of Simulation ===\n");
}

int main() {
    // Seed the random number generator (optional)
    srand(time(NULL));

    simulate_chat(); // Start the chat simulation
    return 0;
}