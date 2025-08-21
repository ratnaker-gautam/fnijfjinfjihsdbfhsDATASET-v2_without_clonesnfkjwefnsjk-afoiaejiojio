//Falcon-180B DATASET v1.0 Category: Encryption ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} EncryptionKey;

EncryptionKey generate_key(char* key_string) {
    EncryptionKey result;
    strncpy(result.key, key_string, MAX_KEY_LENGTH);
    result.key_length = strlen(key_string);
    return result;
}

void encrypt_message(EncryptionKey key, char* message) {
    int j = 0;
    for (int i = 0; i < strlen(message); i++) {
        char c = toupper(message[i]);
        if (isalpha(c)) {
            int index = (int)c - 65;
            j = (j + index - key.key_length) % key.key_length;
            message[i] = key.key[j];
        }
    }
}

void decrypt_message(EncryptionKey key, char* message) {
    int j = 0;
    for (int i = 0; i < strlen(message); i++) {
        char c = toupper(message[i]);
        if (isalpha(c)) {
            int index = (int)c - 65;
            j = (j + index - key.key_length + 26) % key.key_length;
            message[i] = key.key[j];
        }
    }
}

int main() {
    EncryptionKey key = generate_key("SECRETKEY");
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    encrypt_message(key, message);
    printf("Encrypted message: %s\n", message);
    decrypt_message(key, message);
    printf("Decrypted message: %s\n", message);
    return 0;
}