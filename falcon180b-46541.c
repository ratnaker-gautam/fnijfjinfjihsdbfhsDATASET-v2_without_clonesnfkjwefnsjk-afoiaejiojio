//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MESSAGE_SIZE 1024
#define KEY_SIZE 16
#define IV_SIZE 16

void generate_key(char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void generate_iv(char *iv) {
    for (int i = 0; i < IV_SIZE; i++) {
        iv[i] = rand() % 26 + 'a';
    }
}

void encrypt(char *message, char *key, char *iv, char *cipher_text) {
    char plain_text[MESSAGE_SIZE];
    strcpy(plain_text, message);

    int key_index = 0;
    for (int i = 0; i < strlen(plain_text); i++) {
        if (isalpha(plain_text[i])) {
            cipher_text[i] = plain_text[i] ^ key[key_index];
            key_index = (key_index + 1) % KEY_SIZE;
        } else {
            cipher_text[i] = plain_text[i];
        }
    }
}

void decrypt(char *cipher_text, char *key, char *iv, char *message) {
    int key_index = 0;
    for (int i = 0; i < strlen(cipher_text); i++) {
        if (isalpha(cipher_text[i])) {
            message[i] = cipher_text[i] ^ key[key_index];
            key_index = (key_index + 1) % KEY_SIZE;
        } else {
            message[i] = cipher_text[i];
        }
    }
}

int main() {
    char message[MESSAGE_SIZE] = "Hello, world!";
    char key[KEY_SIZE];
    generate_key(key);
    char iv[IV_SIZE];
    generate_iv(iv);

    char cipher_text[MESSAGE_SIZE];
    encrypt(message, key, iv, cipher_text);

    char decrypted_message[MESSAGE_SIZE];
    decrypt(cipher_text, key, iv, decrypted_message);

    printf("Original message: %s\n", message);
    printf("Encrypted message: %s\n", cipher_text);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}