//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 64
#define MAX_TEXT_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char iv[MAX_KEY_LENGTH];
} AES_KEY;

void generate_key(AES_KEY *key) {
    for(int i = 0; i < MAX_KEY_LENGTH; i++) {
        key->key[i] = rand() % 26 + 'a';
        key->iv[i] = rand() % 26 + 'a';
    }
}

void encrypt(char *text, AES_KEY *key) {
    int text_length = strlen(text);
    int key_length = strlen(key->key);
    int iv_length = strlen(key->iv);

    char encrypted_text[MAX_TEXT_LENGTH];
    strcpy(encrypted_text, text);

    for(int i = 0; i < text_length; i++) {
        encrypted_text[i] = encrypted_text[i] ^ key->key[i % key_length];
    }

    strcat(encrypted_text, "\n");

    for(int i = 0; i < iv_length; i++) {
        encrypted_text[text_length + i] = key->iv[i];
    }
}

void decrypt(char *text, AES_KEY *key) {
    int text_length = strlen(text);
    int key_length = strlen(key->key);
    int iv_length = strlen(key->iv);

    char decrypted_text[MAX_TEXT_LENGTH];
    strcpy(decrypted_text, text);

    for(int i = 0; i < text_length - iv_length; i++) {
        decrypted_text[i] = decrypted_text[i] ^ key->key[i % key_length];
    }

    decrypted_text[text_length - iv_length] = '\0';

    printf("Decrypted text: %s\n", decrypted_text);
}

int main() {
    AES_KEY key;
    generate_key(&key);

    char text[MAX_TEXT_LENGTH];
    printf("Enter text to encrypt: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    encrypt(text, &key);

    printf("Encrypted text: %s\n", text);

    decrypt(text, &key);

    return 0;
}