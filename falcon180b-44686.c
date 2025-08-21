//Falcon-180B DATASET v1.0 Category: Encryption ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_SIZE] = '\0';
}

void encrypt(char *message, char *key) {
    int message_len = strlen(message);
    int key_len = strlen(key);
    char *cipher_text = malloc(message_len + 1);
    char *key_index = malloc(key_len + 1);

    strcpy(key_index, key);
    int key_index_len = strlen(key_index);
    int key_index_pos = 0;

    for (int i = 0; i < message_len; i++) {
        char ch = message[i];
        if (isalpha(ch)) {
            ch = (ch - 'a' + key_index[key_index_pos]) % 26 + 'a';
            key_index_pos = (key_index_pos + 1) % key_index_len;
        }
        strncat(cipher_text, &ch, 1);
    }
    cipher_text[message_len] = '\0';

    printf("Encrypted message: %s\n", cipher_text);
    free(cipher_text);
    free(key_index);
}

void decrypt(char *cipher_text, char *key) {
    int cipher_text_len = strlen(cipher_text);
    int key_len = strlen(key);
    char *message = malloc(cipher_text_len + 1);
    char *key_index = malloc(key_len + 1);

    strcpy(key_index, key);
    int key_index_len = strlen(key_index);
    int key_index_pos = 0;

    for (int i = 0; i < cipher_text_len; i++) {
        char ch = cipher_text[i];
        if (isalpha(ch)) {
            ch = (ch - 'a' - key_index[key_index_pos] + 26) % 26 + 'a';
            key_index_pos = (key_index_pos + 1) % key_index_len;
        }
        strncat(message, &ch, 1);
    }
    message[cipher_text_len] = '\0';

    printf("Decrypted message: %s\n", message);
    free(message);
    free(key_index);
}

int main() {
    char message[1000];
    char key[KEY_SIZE + 1];

    printf("Enter a message to encrypt: ");
    fgets(message, 1000, stdin);
    generate_key(key);
    encrypt(message, key);
    decrypt(message, key);

    return 0;
}