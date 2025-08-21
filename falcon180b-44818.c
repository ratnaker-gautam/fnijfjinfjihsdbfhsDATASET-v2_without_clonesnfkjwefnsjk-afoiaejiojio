//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[KEY_SIZE] = '\0';
}

void encrypt(char* message, char* key) {
    int message_length = strlen(message);
    int key_index = 0;

    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = 'A' + ((message[i] - 'A' + key[key_index]) % 26);
            } else {
                message[i] = 'a' + ((message[i] - 'a' + key[key_index]) % 26);
            }
            key_index = (key_index + 1) % KEY_SIZE;
        }
    }
}

void decrypt(char* ciphertext, char* key) {
    int ciphertext_length = strlen(ciphertext);
    int key_index = 0;

    for (int i = 0; i < ciphertext_length; i++) {
        if (isalpha(ciphertext[i])) {
            if (isupper(ciphertext[i])) {
                ciphertext[i] = 'A' + (((ciphertext[i] - 'A' - key[key_index]) % 26) + 26) % 26;
            } else {
                ciphertext[i] = 'a' + (((ciphertext[i] - 'a' - key[key_index]) % 26) + 26) % 26;
            }
            key_index = (key_index + 1) % KEY_SIZE;
        }
    }
}

int main() {
    char message[1000];
    char key[KEY_SIZE + 1];
    char ciphertext[1000];

    printf("Enter message to encrypt: ");
    fgets(message, 1000, stdin);
    message[strcspn(message, "\n")] = '\0';

    generate_key(key);

    encrypt(message, key);

    printf("Encrypted message: %s\n", message);

    decrypt(message, key);

    printf("Decrypted message: %s\n", message);

    return 0;
}