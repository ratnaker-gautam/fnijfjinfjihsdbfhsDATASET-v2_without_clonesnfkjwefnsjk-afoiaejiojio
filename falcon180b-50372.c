//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 32
#define MAX_TEXT_LEN 1024

typedef struct {
    char key[MAX_KEY_LEN];
    int key_len;
    int shift;
} CaesarCipher;

void generate_random_key(char *key, int key_len) {
    for (int i = 0; i < key_len; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_len] = '\0';
}

void caesar_encrypt(char *text, int key_len, int shift) {
    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            char c = toupper(text[i]);
            if (c >= 'A' && c <= 'Z') {
                c = (c - 'A' + shift) % 26 + 'A';
            } else if (c >= 'a' && c <= 'z') {
                c = (c - 'a' + shift) % 26 + 'a';
            }
            text[i] = c;
        }
    }
}

void caesar_decrypt(char *text, int key_len, int shift) {
    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            char c = toupper(text[i]);
            if (c >= 'A' && c <= 'Z') {
                c = (c - 'A' - shift + 26) % 26 + 'A';
            } else if (c >= 'a' && c <= 'z') {
                c = (c - 'a' - shift + 26) % 26 + 'a';
            }
            text[i] = c;
        }
    }
}

int main() {
    CaesarCipher cipher;
    char text[MAX_TEXT_LEN];
    char encrypted_text[MAX_TEXT_LEN];
    char decrypted_text[MAX_TEXT_LEN];
    int text_len, encrypted_text_len, decrypted_text_len;

    printf("Enter the text to encrypt/decrypt: ");
    fgets(text, MAX_TEXT_LEN, stdin);
    text_len = strlen(text);

    generate_random_key(cipher.key, MAX_KEY_LEN);
    cipher.key_len = strlen(cipher.key);
    cipher.shift = rand() % 26;

    caesar_encrypt(text, cipher.key_len, cipher.shift);
    encrypted_text_len = strlen(text);

    printf("Encrypted text: %s\n", text);
    printf("Encryption key: %s\n", cipher.key);
    printf("Key length: %d\n", cipher.key_len);
    printf("Shift: %d\n", cipher.shift);

    caesar_decrypt(text, cipher.key_len, cipher.shift);
    decrypted_text_len = strlen(text);

    printf("Decrypted text: %s\n", text);

    return 0;
}