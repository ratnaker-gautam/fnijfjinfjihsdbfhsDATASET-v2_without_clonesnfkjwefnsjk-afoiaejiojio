//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY_LENGTH 16
#define MESSAGE_LENGTH 32

// Function to generate a random key
void generate_key(unsigned char *key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt a message
void encrypt_message(const unsigned char *message, unsigned char *ciphertext, const unsigned char *key) {
    int i, j;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        unsigned char temp = message[i];
        for (j = 0; j < KEY_LENGTH; j++) {
            temp = (temp + key[j]) % 256;
        }
        ciphertext[i] = temp;
    }
}

// Function to decrypt a ciphertext
void decrypt_ciphertext(const unsigned char *ciphertext, unsigned char *message, const unsigned char *key) {
    int i, j;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        unsigned char temp = ciphertext[i];
        for (j = 0; j < KEY_LENGTH; j++) {
            temp = (temp - key[j]) % 256;
        }
        message[i] = temp;
    }
}

int main() {
    // Generate a random key
    unsigned char key[KEY_LENGTH];
    generate_key(key);

    // Generate a random message
    unsigned char message[MESSAGE_LENGTH];
    for (int i = 0; i < MESSAGE_LENGTH; i++) {
        message[i] = rand() % 256;
    }

    // Encrypt the message
    unsigned char ciphertext[MESSAGE_LENGTH];
    encrypt_message(message, ciphertext, key);

    // Print the ciphertext
    for (int i = 0; i < MESSAGE_LENGTH; i++) {
        printf("%02x", ciphertext[i]);
    }

    // Decrypt the ciphertext
    unsigned char decrypted_message[MESSAGE_LENGTH];
    decrypt_ciphertext(ciphertext, decrypted_message, key);

    // Print the decrypted message
    for (int i = 0; i < MESSAGE_LENGTH; i++) {
        printf("%02x", decrypted_message[i]);
    }

    return 0;
}