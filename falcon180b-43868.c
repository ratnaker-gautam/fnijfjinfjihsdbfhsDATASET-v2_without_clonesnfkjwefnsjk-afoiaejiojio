//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 1000
#define MAX_TEXT_LENGTH 1000000

void generate_key(char* key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        char c = rand() % 26 + 'a';
        key[i] = c;
    }
    key[key_length] = '\0';
}

void encrypt_text(char* key, char* text, char* encrypted_text) {
    int key_length = strlen(key);
    int text_length = strlen(text);
    for (int i = 0; i < text_length; i++) {
        char c = tolower(text[i]);
        if (isalpha(c)) {
            int k = tolower(key[i % key_length]) - 'a';
            if (isupper(c)) {
                c = 'a' + ((c - 'a' + k) % 26);
            } else {
                c = 'a' + ((c - 'a' + k) % 26);
            }
        }
        encrypted_text[i] = c;
    }
    encrypted_text[text_length] = '\0';
}

void decrypt_text(char* key, char* encrypted_text, char* decrypted_text) {
    int key_length = strlen(key);
    int encrypted_text_length = strlen(encrypted_text);
    for (int i = 0; i < encrypted_text_length; i++) {
        char c = encrypted_text[i];
        if (isalpha(c)) {
            int k = tolower(key[i % key_length]) - 'a';
            if (isupper(c)) {
                c = 'a' + (((c - 'a' - k + 26) % 26));
            } else {
                c = 'a' + (((c - 'a' - k + 26) % 26));
            }
        }
        decrypted_text[i] = c;
    }
    decrypted_text[encrypted_text_length] = '\0';
}

int main() {
    char key[MAX_KEY_LENGTH];
    char text[MAX_TEXT_LENGTH];
    char encrypted_text[MAX_TEXT_LENGTH];
    char decrypted_text[MAX_TEXT_LENGTH];

    generate_key(key, 10);
    printf("Key: %s\n", key);

    printf("Enter text to encrypt: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    encrypt_text(key, text, encrypted_text);
    printf("Encrypted text: %s\n", encrypted_text);

    decrypt_text(key, encrypted_text, decrypted_text);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}