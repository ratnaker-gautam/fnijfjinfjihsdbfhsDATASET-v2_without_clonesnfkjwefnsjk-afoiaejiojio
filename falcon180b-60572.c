//Falcon-180B DATASET v1.0 Category: Encryption ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 8

void generate_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[KEY_LENGTH] = '\0';
}

void encrypt(char* message, char* key) {
    int message_length = strlen(message);
    char encrypted_message[message_length + 1];
    encrypted_message[message_length] = '\0';

    for (int i = 0; i < message_length; i++) {
        char c = message[i];
        if (isalpha(c)) {
            int index = (int)c - 65;
            if (isupper(c)) {
                index += 13;
            }
            c = (char)(((index + (int)key[i % KEY_LENGTH]) % 26) + 65);
        }
        encrypted_message[i] = c;
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char* encrypted_message, char* key) {
    int encrypted_message_length = strlen(encrypted_message);
    char decrypted_message[encrypted_message_length + 1];
    decrypted_message[encrypted_message_length] = '\0';

    for (int i = 0; i < encrypted_message_length; i++) {
        char c = encrypted_message[i];
        if (isalpha(c)) {
            int index = (int)c - 65;
            if (isupper(c)) {
                index -= 13;
            }
            c = (char)(((index - (int)key[i % KEY_LENGTH]) % 26) + 65);
        }
        decrypted_message[i] = c;
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[100];
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    char key[KEY_LENGTH + 1];
    generate_key(key);

    printf("Key: %s\n", key);
    encrypt(message, key);
    decrypt(message, key);

    return 0;
}