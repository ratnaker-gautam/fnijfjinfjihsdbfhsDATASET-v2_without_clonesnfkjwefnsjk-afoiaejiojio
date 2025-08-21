//Falcon-180B DATASET v1.0 Category: Encryption ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 256
#define MAX_ENCRYPTED_MESSAGE_LENGTH (MAX_MESSAGE_LENGTH + MAX_KEY_LENGTH)

int main() {
    char key[MAX_KEY_LENGTH + 1];
    char message[MAX_MESSAGE_LENGTH + 1];
    char encrypted_message[MAX_ENCRYPTED_MESSAGE_LENGTH + 1];
    int key_length, message_length;

    printf("Enter the key: ");
    fgets(key, MAX_KEY_LENGTH + 1, stdin);
    key_length = strlen(key);

    printf("Enter the message: ");
    fgets(message, MAX_MESSAGE_LENGTH + 1, stdin);
    message_length = strlen(message);

    encrypt(key, key_length, message, message_length, encrypted_message);

    printf("Encrypted message: %s\n", encrypted_message);

    return 0;
}

void encrypt(char *key, int key_length, char *message, int message_length, char *encrypted_message) {
    int i, j;
    char encrypted_character;

    for (i = 0, j = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            encrypted_character = (char) ((int) message[i] + (int) key[j % key_length] - 65);
            if (encrypted_character < 65) {
                encrypted_character += 26;
            }
            else if (encrypted_character > 90) {
                encrypted_character -= 26;
            }
            encrypted_message[i] = encrypted_character;
            j++;
        }
        else {
            encrypted_message[i] = message[i];
        }
    }
    encrypted_message[message_length] = '\0';
}