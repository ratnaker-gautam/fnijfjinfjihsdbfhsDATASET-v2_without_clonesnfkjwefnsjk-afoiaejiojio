//Falcon-180B DATASET v1.0 Category: Encryption ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 256

void encrypt(char *message, char *key) {
    int i, j, k;
    char encrypted_message[MAX_MESSAGE_LENGTH];

    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            encrypted_message[j++] = (char) ((int) message[i] + (int) key[i % MAX_KEY_LENGTH] - 65);
        } else {
            encrypted_message[j++] = message[i];
        }
    }

    encrypted_message[j] = '\0';
    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char *encrypted_message, char *key) {
    int i, j, k;
    char decrypted_message[MAX_MESSAGE_LENGTH];

    for (i = 0, j = 0; encrypted_message[i]!= '\0'; i++) {
        if (isalpha(encrypted_message[i])) {
            decrypted_message[j++] = (char) ((int) encrypted_message[i] - (int) key[i % MAX_KEY_LENGTH] + 65);
        } else {
            decrypted_message[j++] = encrypted_message[i];
        }
    }

    decrypted_message[j] = '\0';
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