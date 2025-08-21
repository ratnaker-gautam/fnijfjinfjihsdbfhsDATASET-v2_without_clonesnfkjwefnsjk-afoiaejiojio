//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 128

// Structure to hold the message and key
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
} message_key_t;

// Function to encrypt the message using Caesar Cipher
void caesar_encrypt(message_key_t *message, int shift) {
    int i;
    for (i = 0; i < strlen(message->message); i++) {
        message->message[i] = (message->message[i] + shift) % 26;
    }
}

// Function to decrypt the message using Caesar Cipher
void caesar_decrypt(message_key_t *message, int shift) {
    int i;
    for (i = 0; i < strlen(message->message); i++) {
        message->message[i] = (message->message[i] - shift) % 26;
    }
}

// Function to encrypt the message using Vigenere Cipher
void vigenere_encrypt(message_key_t *message, char *key) {
    int i;
    for (i = 0; i < strlen(message->message); i++) {
        message->message[i] = (message->message[i] + (key[i % strlen(key)] - 'A' + 1) % 26) % 26;
    }
}

// Function to decrypt the message using Vigenere Cipher
void vigenere_decrypt(message_key_t *message, char *key) {
    int i;
    for (i = 0; i < strlen(message->message); i++) {
        message->message[i] = (message->message[i] - (key[i % strlen(key)] - 'A' + 1) % 26) % 26;
    }
}

int main() {
    // Create a message and key
    message_key_t message = {"Hello World!"};
    char key[] = {"TheQuickBrownFox"};

    // Encrypt the message using Caesar Cipher
    caesar_encrypt(&message, 3);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message.message);

    // Decrypt the message using Caesar Cipher
    caesar_decrypt(&message, 3);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message.message);

    // Encrypt the message using Vigenere Cipher
    vigenere_encrypt(&message, key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message.message);

    // Decrypt the message using Vigenere Cipher
    vigenere_decrypt(&message, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message.message);

    return 0;
}