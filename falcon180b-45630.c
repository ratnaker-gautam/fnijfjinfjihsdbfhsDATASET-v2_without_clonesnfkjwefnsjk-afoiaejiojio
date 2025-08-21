//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_LEN 32
#define MAX_PLAIN_TEXT_LEN 1000

void generate_key(char* key, int key_len) {
    int i;
    for (i = 0; i < key_len; i++) {
        key[i] = rand() % 26 + 'a'; // generate a random lowercase letter
    }
    key[key_len] = '\0'; // null-terminate the string
}

void encrypt(char* plain_text, char* key, char* cipher_text) {
    int i, j;
    for (i = 0, j = 0; i < strlen(plain_text) && j < MAX_PLAIN_TEXT_LEN; i++) {
        if (isalpha(plain_text[i])) {
            cipher_text[j] = (char)(tolower(plain_text[i]) + (int)key[i % strlen(key)]);
            j++;
        }
    }
    cipher_text[j] = '\0'; // null-terminate the string
}

void decrypt(char* cipher_text, char* key, char* plain_text) {
    int i, j;
    for (i = 0, j = 0; i < strlen(cipher_text) && j < MAX_PLAIN_TEXT_LEN; i++) {
        if (isalpha(cipher_text[i])) {
            plain_text[j] = (char)(tolower(cipher_text[i]) - (int)key[i % strlen(key)]);
            j++;
        }
    }
    plain_text[j] = '\0'; // null-terminate the string
}

int main() {
    char plain_text[MAX_PLAIN_TEXT_LEN];
    char key[MAX_KEY_LEN];
    char cipher_text[MAX_PLAIN_TEXT_LEN];

    printf("Enter a plain text message: ");
    fgets(plain_text, MAX_PLAIN_TEXT_LEN, stdin);

    generate_key(key, strlen(plain_text));

    encrypt(plain_text, key, cipher_text);

    printf("Encrypted message: %s\n", cipher_text);

    decrypt(cipher_text, key, plain_text);

    printf("Decrypted message: %s\n", plain_text);

    return 0;
}