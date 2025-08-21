//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100

void generate_key(char key[], int length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int charset_length = strlen(charset);

    for (int i = 0; i < length; i++) {
        key[i] = charset[rand() % charset_length];
    }

    key[length] = '\0';
}

void encrypt(char message[], char key[]) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    if (key_length == 0) {
        printf("Error: Key cannot be empty.\n");
        exit(1);
    }

    if (message_length % key_length!= 0) {
        printf("Error: Message length must be a multiple of key length.\n");
        exit(1);
    }

    char encrypted_message[message_length];
    int j = 0;

    for (int i = 0; i < message_length; i++) {
        encrypted_message[i] = message[i % key_length] ^ key[j];
        j = (j + 1) % key_length;
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char encrypted_message[], char key[]) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);

    if (key_length == 0) {
        printf("Error: Key cannot be empty.\n");
        exit(1);
    }

    if (encrypted_message_length % key_length!= 0) {
        printf("Error: Encrypted message length must be a multiple of key length.\n");
        exit(1);
    }

    char decrypted_message[encrypted_message_length];
    int j = 0;

    for (int i = 0; i < encrypted_message_length; i++) {
        decrypted_message[i] = encrypted_message[i % key_length] ^ key[j];
        j = (j + 1) % key_length;
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char key[MAX_KEY_LENGTH];
    generate_key(key, 10);
    char message[] = "Hello World!";

    encrypt(message, key);
    decrypt(message, key);

    return 0;
}