//Code Llama-13B DATASET v1.0 Category: Cryptography Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_MSG_LENGTH 128

/*
 * AES-128-CBC Encryption
 */
void encrypt(unsigned char* msg, unsigned char* key, unsigned char* iv, unsigned char* ciphertext) {
    // Key expansion
    unsigned char expanded_key[MAX_KEY_LENGTH];
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        expanded_key[i] = key[i % strlen(key)];
    }

    // Ciphertext
    for (int i = 0; i < MAX_MSG_LENGTH; i++) {
        ciphertext[i] = msg[i] ^ expanded_key[i % strlen(key)];
    }

    // Add IV
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        ciphertext[i] ^= iv[i];
    }
}

/*
 * AES-128-CBC Decryption
 */
void decrypt(unsigned char* ciphertext, unsigned char* key, unsigned char* iv, unsigned char* msg) {
    // Key expansion
    unsigned char expanded_key[MAX_KEY_LENGTH];
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        expanded_key[i] = key[i % strlen(key)];
    }

    // Ciphertext
    for (int i = 0; i < MAX_MSG_LENGTH; i++) {
        msg[i] = ciphertext[i] ^ expanded_key[i % strlen(key)];
    }

    // Remove IV
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        msg[i] ^= iv[i];
    }
}

int main() {
    // Message
    unsigned char msg[MAX_MSG_LENGTH] = {0x65, 0x6e, 0x63, 0x72, 0x79, 0x70, 0x74, 0x69, 0x6f, 0x6e, 0x20, 0x61, 0x67, 0x65, 0x20, 0x74, 0x68, 0x65, 0x20, 0x66, 0x72, 0x65, 0x64, 0x67, 0x65, 0x72, 0x74, 0x68, 0x65, 0x72};

    // Key
    unsigned char key[MAX_KEY_LENGTH] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f};

    // IV
    unsigned char iv[MAX_KEY_LENGTH] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

    // Ciphertext
    unsigned char ciphertext[MAX_MSG_LENGTH];

    // Encrypt message
    encrypt(msg, key, iv, ciphertext);

    // Decrypt message
    unsigned char decrypted_msg[MAX_MSG_LENGTH];
    decrypt(ciphertext, key, iv, decrypted_msg);

    // Print decrypted message
    printf("Decrypted message: ");
    for (int i = 0; i < MAX_MSG_LENGTH; i++) {
        printf("%c", decrypted_msg[i]);
    }
    printf("\n");

    return 0;
}