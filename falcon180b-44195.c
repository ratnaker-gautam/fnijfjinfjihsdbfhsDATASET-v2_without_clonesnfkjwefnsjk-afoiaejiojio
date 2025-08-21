//Falcon-180B DATASET v1.0 Category: Encryption ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 32
#define MAX_MESSAGE_SIZE 1024

void encrypt(char* message, char* key) {
    int i, j, key_index = 0;
    char encrypted_message[MAX_MESSAGE_SIZE];
    memset(encrypted_message, 0, MAX_MESSAGE_SIZE);

    for (i = 0; message[i]!= '\0'; i++) {
        if (isalnum(message[i])) {
            encrypted_message[i] = message[i] ^ key[key_index];
            key_index++;
            if (key_index == MAX_KEY_SIZE) {
                key_index = 0;
            }
        } else {
            encrypted_message[i] = message[i];
        }
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char* encrypted_message, char* key) {
    int i, j, key_index = 0;
    char decrypted_message[MAX_MESSAGE_SIZE];
    memset(decrypted_message, 0, MAX_MESSAGE_SIZE);

    for (i = 0; encrypted_message[i]!= '\0'; i++) {
        if (isalnum(encrypted_message[i])) {
            decrypted_message[i] = encrypted_message[i] ^ key[key_index];
            key_index++;
            if (key_index == MAX_KEY_SIZE) {
                key_index = 0;
            }
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[MAX_MESSAGE_SIZE];
    char key[MAX_KEY_SIZE];
    int i;

    printf("Enter message to encrypt/decrypt: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);

    printf("Enter encryption/decryption key: ");
    fgets(key, MAX_KEY_SIZE, stdin);

    // remove newline character from key
    key[strcspn(key, "\n")] = '\0';

    printf("Encrypted message: ");
    encrypt(message, key);

    printf("\nDecrypted message: ");
    decrypt(message, key);

    return 0;
}