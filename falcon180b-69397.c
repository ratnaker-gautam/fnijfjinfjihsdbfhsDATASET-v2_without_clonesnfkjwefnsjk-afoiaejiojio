//Falcon-180B DATASET v1.0 Category: Encryption ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

void encrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    char encrypted_message[MAX_MESSAGE_LENGTH];
    int i, j, k;

    for (i = 0, j = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            encrypted_message[j++] = (char) ((int) message[i] + (int) key[i % key_length]);
        } else {
            encrypted_message[j++] = message[i];
        }
    }

    encrypted_message[j] = '\0';
    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char *encrypted_message, char *key) {
    int message_length = strlen(encrypted_message);
    int key_length = strlen(key);
    char decrypted_message[MAX_MESSAGE_LENGTH];
    int i, j, k;

    for (i = 0, j = 0; i < message_length; i++) {
        if (isalpha(encrypted_message[i])) {
            decrypted_message[j++] = (char) ((int) encrypted_message[i] - (int) key[i % key_length]);
        } else {
            decrypted_message[j++] = encrypted_message[i];
        }
    }

    decrypted_message[j] = '\0';
    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[MAX_MESSAGE_LENGTH] = "Hello, World!";
    char key[MAX_KEY_LENGTH] = "secret";

    encrypt(message, key);
    decrypt(message, key);

    return 0;
}