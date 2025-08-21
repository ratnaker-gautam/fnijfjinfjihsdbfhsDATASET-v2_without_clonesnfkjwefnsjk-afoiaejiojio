//Falcon-180B DATASET v1.0 Category: Encryption ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

void encrypt(char* message, char* key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int i, j;

    for (i = 0, j = 0; i < message_length; i++) {
        message[i] = message[i] ^ key[j];
        j++;
        if (j == key_length) {
            j = 0;
        }
    }
}

void decrypt(char* encrypted_message, char* key) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);
    int i, j;

    for (i = 0, j = 0; i < encrypted_message_length; i++) {
        encrypted_message[i] = encrypted_message[i] ^ key[j];
        j++;
        if (j == key_length) {
            j = 0;
        }
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH] = "This is a secret message.";
    char key[MAX_KEY_LENGTH] = "mysecretkey";

    printf("Original message: %s\n", message);
    encrypt(message, key);
    printf("Encrypted message: %s\n", message);

    char encrypted_message[MAX_MESSAGE_LENGTH];
    strcpy(encrypted_message, message);

    decrypt(encrypted_message, key);
    printf("Decrypted message: %s\n", encrypted_message);

    return 0;
}