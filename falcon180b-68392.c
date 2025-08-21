//Falcon-180B DATASET v1.0 Category: Encryption ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 64

void encrypt(char *message, char *key) {
    int i, j;
    char cipher_text[strlen(message)];
    char pad_text[BLOCK_SIZE];
    int pad_len = BLOCK_SIZE - (strlen(message) % BLOCK_SIZE);

    // Add padding to the message
    for (i = 0; i < pad_len; i++) {
        pad_text[i] = (char)pad_len;
    }
    strcat(pad_text, message);

    // Encrypt the message using the key
    for (i = 0, j = 0; i < strlen(pad_text); i += KEY_SIZE, j += KEY_SIZE) {
        int k;
        for (k = 0; k < KEY_SIZE; k++) {
            cipher_text[j + k] = pad_text[i + k] ^ key[k];
        }
    }

    // Remove the padding from the cipher text
    int len = strlen(cipher_text);
    while (len % BLOCK_SIZE!= 0) {
        len--;
        cipher_text[len] = '\0';
    }

    printf("Encrypted message: %s\n", cipher_text);
}

void decrypt(char *cipher_text, char *key) {
    int i, j;
    char message[strlen(cipher_text)];
    char pad_text[BLOCK_SIZE];
    int pad_len = cipher_text[strlen(cipher_text) - 1];

    // Remove the padding from the cipher text
    int len = strlen(cipher_text) - pad_len;
    strncpy(message, cipher_text, len);

    // Decrypt the message using the key
    for (i = 0, j = 0; i < strlen(message); i += KEY_SIZE, j += KEY_SIZE) {
        int k;
        for (k = 0; k < KEY_SIZE; k++) {
            message[j + k] = message[i + k] ^ key[k];
        }
    }

    printf("Decrypted message: %s\n", message);
}

int main() {
    char message[1000];
    char key[KEY_SIZE];

    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);

    printf("Enter a key: ");
    fgets(key, sizeof(key), stdin);

    encrypt(message, key);
    decrypt(message, key);

    return 0;
}