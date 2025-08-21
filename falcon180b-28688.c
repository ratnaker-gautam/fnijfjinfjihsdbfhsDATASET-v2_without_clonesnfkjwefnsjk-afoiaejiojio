//Falcon-180B DATASET v1.0 Category: Encryption ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_TEXT_LENGTH 1000000

void generate_key(char* key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_length] = '\0';
}

void encrypt(char* key, char* text, char* encrypted_text) {
    int key_length = strlen(key);
    int text_length = strlen(text);
    int encrypted_text_length = 0;

    for (int i = 0; i < text_length; i++) {
        char c = toupper(text[i]);
        if (isalpha(c)) {
            int index = c - 'A';
            encrypted_text[encrypted_text_length++] = (char) ((index + key_length) % 26 + 'A');
        } else {
            encrypted_text[encrypted_text_length++] = c;
        }
    }
    encrypted_text[encrypted_text_length] = '\0';
}

void decrypt(char* key, char* encrypted_text, char* decrypted_text) {
    int key_length = strlen(key);
    int encrypted_text_length = strlen(encrypted_text);
    int decrypted_text_length = 0;

    for (int i = 0; i < encrypted_text_length; i++) {
        char c = encrypted_text[i];
        if (isalpha(c)) {
            int index = c - 'A';
            char decrypted_c = (char) ((index - key_length + 26) % 26 + 'A');
            decrypted_text[decrypted_text_length++] = decrypted_c;
        } else {
            decrypted_text[decrypted_text_length++] = c;
        }
    }
    decrypted_text[decrypted_text_length] = '\0';
}

int main() {
    char key[MAX_KEY_LENGTH];
    char text[MAX_TEXT_LENGTH];
    char encrypted_text[MAX_TEXT_LENGTH];
    char decrypted_text[MAX_TEXT_LENGTH];

    generate_key(key, MAX_KEY_LENGTH);
    printf("Key: %s\n", key);

    printf("Enter plaintext message: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);
    text[strcspn(text, "\n")] = '\0';

    encrypt(key, text, encrypted_text);
    printf("Encrypted message: %s\n", encrypted_text);

    decrypt(key, encrypted_text, decrypted_text);
    printf("Decrypted message: %s\n", decrypted_text);

    return 0;
}