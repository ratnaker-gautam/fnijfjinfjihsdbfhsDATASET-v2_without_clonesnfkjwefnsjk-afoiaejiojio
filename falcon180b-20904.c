//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_KEY_SIZE 64
#define MAX_TEXT_SIZE 1024

char *generate_key(int key_size) {
    char *key = malloc(key_size + 1);
    if (key == NULL) {
        printf("Error: failed to allocate memory for key.\n");
        exit(1);
    }

    for (int i = 0; i < key_size; i++) {
        key[i] = 'a' + rand() % 26;
    }
    key[key_size] = '\0';
    return key;
}

void encrypt(char *key, char *text) {
    int key_index = 0;
    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            text[i] = 'a' + (text[i] - 'a' + key[key_index] - 'a') % 26;
            key_index = (key_index + 1) % strlen(key);
        }
    }
}

void decrypt(char *key, char *text) {
    int key_index = 0;
    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            text[i] = 'a' + (text[i] - 'a' - key[key_index] + 26) % 26;
            key_index = (key_index + 1) % strlen(key);
        }
    }
}

int main() {
    char *key = generate_key(MAX_KEY_SIZE);
    char *text = malloc(MAX_TEXT_SIZE + 1);
    if (text == NULL) {
        printf("Error: failed to allocate memory for text.\n");
        exit(1);
    }

    printf("Enter text to encrypt:\n");
    fgets(text, MAX_TEXT_SIZE, stdin);
    text[strcspn(text, "\n")] = '\0';

    encrypt(key, text);
    printf("Encrypted text: %s\n", text);

    decrypt(key, text);
    printf("Decrypted text: %s\n", text);

    free(key);
    free(text);
    return 0;
}