//Falcon-180B DATASET v1.0 Category: Encryption ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} Key;

void generate_key(char* key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char* message, Key* key) {
    int message_length = strlen(message);
    char encrypted_message[MAX_MESSAGE_LENGTH];
    encrypted_message[0] = '\0';

    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            char encrypted_char = 'a' + ((message[i] - 'a' + key->key[i % key->key_length] - 'a') % 26);
            strncat(encrypted_message, &encrypted_char, 1);
        } else {
            strncat(encrypted_message, &message[i], 1);
        }
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char* encrypted_message, Key* key) {
    int encrypted_message_length = strlen(encrypted_message);
    char decrypted_message[MAX_MESSAGE_LENGTH];
    decrypted_message[0] = '\0';

    for (int i = 0; i < encrypted_message_length; i++) {
        if (isalpha(encrypted_message[i])) {
            char decrypted_char = 'a' + ((encrypted_message[i] - 'a' - key->key[i % key->key_length] + 26) % 26);
            strncat(decrypted_message, &decrypted_char, 1);
        } else {
            strncat(decrypted_message, &encrypted_message[i], 1);
        }
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    Key key;
    generate_key(key.key, MAX_KEY_LENGTH);

    char message[MAX_MESSAGE_LENGTH];
    printf("Enter message to encrypt: ");
    scanf("%s", message);

    encrypt(message, &key);
    decrypt(message, &key);

    return 0;
}