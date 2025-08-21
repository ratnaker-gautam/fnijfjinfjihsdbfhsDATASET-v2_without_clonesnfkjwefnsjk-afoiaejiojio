//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

void encrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int i, j;

    if (key_length > MAX_KEY_LENGTH) {
        printf("Error: Key is too long\n");
        exit(1);
    }

    char encrypted_message[MAX_MESSAGE_LENGTH];
    encrypted_message[0] = '\0';

    for (i = 0, j = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            int shift = (int)key[j] - 97;
            if (isupper(c)) {
                encrypted_message[i] = (char)(((int)c - 65 + shift) % 26 + 65);
            } else {
                encrypted_message[i] = (char)(((int)c - 97 + shift) % 26 + 97);
            }
        } else {
            encrypted_message[i] = c;
        }
        j++;
        if (j >= key_length) {
            j = 0;
        }
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char *encrypted_message, char *key) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);
    int i, j;

    if (key_length > MAX_KEY_LENGTH) {
        printf("Error: Key is too long\n");
        exit(1);
    }

    char decrypted_message[MAX_MESSAGE_LENGTH];
    decrypted_message[0] = '\0';

    for (i = 0, j = 0; i < encrypted_message_length; i++) {
        char c = encrypted_message[i];
        if (isalpha(c)) {
            int shift = (int)key[j] - 97;
            if (isupper(c)) {
                decrypted_message[i] = (char)(((int)c - 65 - shift + 26) % 26 + 65);
            } else {
                decrypted_message[i] = (char)(((int)c - 97 - shift + 26) % 26 + 97);
            }
        } else {
            decrypted_message[i] = c;
        }
        j++;
        if (j >= key_length) {
            j = 0;
        }
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    printf("Enter key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    encrypt(message, key);
    decrypt(message, key);

    return 0;
}