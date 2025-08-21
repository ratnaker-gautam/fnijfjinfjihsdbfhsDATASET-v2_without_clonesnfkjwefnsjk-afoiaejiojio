//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_LENGTH 32
#define MAX_TEXT_LENGTH 1024

void generate_key(char *key) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>?/~`";
    int key_length = rand() % MAX_KEY_LENGTH + 1;

    for (int i = 0; i < key_length; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
}

void encrypt_text(char *text, char *key) {
    int text_length = strlen(text);
    int key_length = strlen(key);

    for (int i = 0; i < text_length; i++) {
        int key_index = i % key_length;
        text[i] = text[i] ^ key[key_index];
    }
}

void decrypt_text(char *text, char *key) {
    int text_length = strlen(text);
    int key_length = strlen(key);

    for (int i = 0; i < text_length; i++) {
        int key_index = i % key_length;
        text[i] = text[i] ^ key[key_index];
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter the text to be encrypted: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    generate_key(key);

    encrypt_text(text, key);

    printf("Encrypted text: %s\n", text);

    decrypt_text(text, key);

    printf("Decrypted text: %s\n", text);

    return 0;
}