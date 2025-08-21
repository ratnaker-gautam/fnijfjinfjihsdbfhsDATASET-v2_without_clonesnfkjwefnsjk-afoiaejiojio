//Falcon-180B DATASET v1.0 Category: Encryption ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1024
#define MAX_ENCRYPTED_MESSAGE_LENGTH (MAX_MESSAGE_LENGTH * 2)

typedef struct {
    char key[MAX_KEY_LENGTH + 1];
    char message[MAX_MESSAGE_LENGTH + 1];
    char encrypted_message[MAX_ENCRYPTED_MESSAGE_LENGTH + 1];
} encryption_t;

void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = (char) rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(encryption_t* encryption) {
    char* key = encryption->key;
    char* message = encryption->message;
    char* encrypted_message = encryption->encrypted_message;

    int message_length = strlen(message);
    int key_length = strlen(key);

    int j = 0;
    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                encrypted_message[i * 2] = (char) ((message[i] - 'A' + (int) key[j] - 97) % 26 + 'A');
                encrypted_message[i * 2 + 1] = (char) ((message[i] - 'a' + (int) key[(j + 1) % key_length] - 97) % 26 + 'a');
            } else {
                encrypted_message[i * 2] = (char) ((message[i] - 'a' + (int) key[j] - 97) % 26 + 'a');
                encrypted_message[i * 2 + 1] = (char) ((message[i] - 'A' + (int) key[(j + 1) % key_length] - 97) % 26 + 'A');
            }
            j = (j + 1) % key_length;
        } else {
            encrypted_message[i * 2] = message[i];
            encrypted_message[i * 2 + 1] = message[i];
        }
    }

    encrypted_message[message_length * 2] = '\0';
}

int main() {
    encryption_t encryption;

    generate_key(encryption.key, MAX_KEY_LENGTH);
    printf("Key: %s\n", encryption.key);

    printf("Enter message to encrypt: ");
    fgets(encryption.message, MAX_MESSAGE_LENGTH, stdin);

    encrypt(&encryption);
    printf("Encrypted message: %s\n", encryption.encrypted_message);

    return 0;
}