//Falcon-180B DATASET v1.0 Category: Encryption ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void encrypt(char* message, char* key, char* encrypted_message) {
    int message_length = strlen(message);
    int encrypted_length = message_length + 1;
    int key_index = 0;

    for (int i = 0; i < message_length; i++) {
        encrypted_message[i] = message[i] ^ key[key_index];
        if (i % BLOCK_SIZE == 0 && i < message_length - 1) {
            key_index = (key_index + 1) % KEY_LENGTH;
        }
    }

    encrypted_message[encrypted_length - 1] = '\0';
}

void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    int encrypted_length = strlen(encrypted_message);
    int decrypted_length = encrypted_length - 1;
    int key_index = 0;

    for (int i = 0; i < encrypted_length; i++) {
        decrypted_message[i] = encrypted_message[i] ^ key[key_index];
        if (i % BLOCK_SIZE == 0 && i < encrypted_length - 1) {
            key_index = (key_index + 1) % KEY_LENGTH;
        }
    }

    decrypted_message[decrypted_length] = '\0';
}

int main() {
    char message[100] = "Hello, world!";
    char key[KEY_LENGTH] = "mysecretkey";
    char encrypted_message[100];
    char decrypted_message[100];

    encrypt(message, key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(encrypted_message, key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}