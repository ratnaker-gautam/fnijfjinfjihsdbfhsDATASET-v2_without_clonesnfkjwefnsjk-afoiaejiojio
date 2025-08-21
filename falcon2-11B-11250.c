//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Encryption function
void encrypt(char* message, char* key) {
    int key_length = strlen(key);
    int message_length = strlen(message);

    char encrypted_message[message_length + 1];
    for (int i = 0; i < message_length; i++) {
        int index = (i * key_length) % message_length;
        encrypted_message[i] = message[index];
    }
    encrypted_message[message_length] = '\0';

    // Print encrypted message
    printf("Encrypted message: %s\n", encrypted_message);
}

// Decryption function
void decrypt(char* encrypted_message, char* key) {
    int key_length = strlen(key);
    int encrypted_message_length = strlen(encrypted_message);

    char decrypted_message[encrypted_message_length];
    for (int i = 0; i < encrypted_message_length; i++) {
        int index = (i * key_length) % encrypted_message_length;
        decrypted_message[i] = encrypted_message[index];
    }
    decrypted_message[encrypted_message_length] = '\0';

    // Print decrypted message
    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    // Generate a random key
    char key[8] = "key";

    // Generate a random message
    char message[100];
    for (int i = 0; i < 100; i++) {
        message[i] = 'A' + rand() % 26;
    }

    // Encrypt the message
    encrypt(message, key);

    // Decrypt the encrypted message
    char encrypted_message[100];
    for (int i = 0; i < 100; i++) {
        encrypted_message[i] = 'A' + rand() % 26;
    }
    decrypt(encrypted_message, key);

    return 0;
}