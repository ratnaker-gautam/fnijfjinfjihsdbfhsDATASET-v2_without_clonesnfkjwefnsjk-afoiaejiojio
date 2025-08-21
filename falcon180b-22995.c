//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 256

int main() {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH + 1];
    char decrypted_message[MAX_MESSAGE_LENGTH + 1];

    printf("Enter the key: ");
    scanf("%s", key);

    printf("Enter the message to encrypt: ");
    scanf("%s", message);

    encrypt(key, message, encrypted_message);

    printf("Encrypted message: %s\n", encrypted_message);

    printf("Enter the encrypted message to decrypt: ");
    scanf("%s", encrypted_message);

    decrypt(key, encrypted_message, decrypted_message);

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}

void encrypt(char key[], char message[], char encrypted_message[]) {
    int i, j;
    char shifted_key[MAX_KEY_LENGTH];

    for (i = 0; i < strlen(key); i++) {
        shifted_key[i] = key[i];
    }

    for (i = 0; i < strlen(key); i++) {
        shifted_key[i] = tolower(shifted_key[i]);
    }

    for (i = 0; i < strlen(message); i++) {
        message[i] = tolower(message[i]);
    }

    for (i = 0; i < strlen(message); i++) {
        for (j = 0; j < strlen(key); j++) {
            if (message[i] == shifted_key[j]) {
                encrypted_message[i] = message[i];
                break;
            }
        }
    }
}

void decrypt(char key[], char encrypted_message[], char decrypted_message[]) {
    int i, j;
    char shifted_key[MAX_KEY_LENGTH];

    for (i = 0; i < strlen(key); i++) {
        shifted_key[i] = key[i];
    }

    for (i = 0; i < strlen(key); i++) {
        shifted_key[i] = tolower(shifted_key[i]);
    }

    for (i = 0; i < strlen(encrypted_message); i++) {
        for (j = 0; j < strlen(key); j++) {
            if (encrypted_message[i] == shifted_key[j]) {
                decrypted_message[i] = encrypted_message[i];
                break;
            }
        }
    }
}