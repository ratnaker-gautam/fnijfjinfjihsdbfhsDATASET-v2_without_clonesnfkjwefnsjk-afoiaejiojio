//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY_LENGTH 16

void generate_key(char* key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_LENGTH] = '\0';
}

void encrypt(char* message, char* key) {
    int i, j;
    char encrypted_message[1000];
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            encrypted_message[j++] = (char) ((message[i] - 'a' + key[i % KEY_LENGTH] - 'a') % 26 + 'a');
        } else {
            encrypted_message[j++] = message[i];
        }
    }
    encrypted_message[j] = '\0';
    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char* encrypted_message, char* key) {
    int i, j;
    char decrypted_message[1000];
    for (i = 0, j = 0; encrypted_message[i]!= '\0'; i++) {
        if (isalpha(encrypted_message[i])) {
            decrypted_message[j++] = (char) ((encrypted_message[i] - 'a' + 26 - key[i % KEY_LENGTH] + 'a') % 26 + 'a');
        } else {
            decrypted_message[j++] = encrypted_message[i];
        }
    }
    decrypted_message[j] = '\0';
    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[1000];
    char key[KEY_LENGTH + 1];

    printf("Enter message to encrypt: ");
    fgets(message, 1000, stdin);

    generate_key(key);
    encrypt(message, key);

    printf("Enter encrypted message to decrypt: ");
    fgets(message, 1000, stdin);

    decrypt(message, key);

    return 0;
}