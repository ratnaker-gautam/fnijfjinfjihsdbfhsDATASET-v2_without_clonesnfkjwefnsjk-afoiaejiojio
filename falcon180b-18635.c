//Falcon-180B DATASET v1.0 Category: Encryption ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 64
#define MAX_ENCRYPTION_LENGTH 1024

char *encrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int i, j, k;
    char encrypted_message[MAX_ENCRYPTION_LENGTH];

    if (key_length > MAX_KEY_LENGTH) {
        printf("Error: Key is too long.\n");
        exit(1);
    }

    for (i = 0, j = 0; i < message_length; i++) {
        char plaintext = message[i];
        char ciphertext = 0;

        for (k = 0; k < key_length; k++) {
            char key_char = key[k];
            ciphertext += plaintext ^ key_char;
        }

        encrypted_message[j++] = ciphertext;
    }

    encrypted_message[j] = '\0';

    return encrypted_message;
}

int main() {
    char message[MAX_ENCRYPTION_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_ENCRYPTION_LENGTH, stdin);

    printf("Enter a key to encrypt the message: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    char *encrypted_message = encrypt(message, key);

    printf("Encrypted message: %s\n", encrypted_message);

    return 0;
}