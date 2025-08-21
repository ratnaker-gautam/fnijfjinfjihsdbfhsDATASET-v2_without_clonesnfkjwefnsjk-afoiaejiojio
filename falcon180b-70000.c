//Falcon-180B DATASET v1.0 Category: Encryption ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 16
#define MAX_TEXT_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} encryption_key_t;

int generate_key(char *key, int key_length) {
    int i;
    for (i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    return 0;
}

int encrypt_text(char *text, encryption_key_t *key) {
    int i, j;
    for (i = 0, j = 0; text[i]!= '\0'; i++) {
        if (isalpha(text[i])) {
            text[i] = (text[i] - 'a' + key->key[j % key->key_length]) % 26 + 'a';
            j++;
        }
    }
    return 0;
}

int decrypt_text(char *text, encryption_key_t *key) {
    int i, j;
    for (i = 0, j = 0; text[i]!= '\0'; i++) {
        if (isalpha(text[i])) {
            text[i] = (text[i] - 'a' - key->key[j % key->key_length] + 26) % 26 + 'a';
            j++;
        }
    }
    return 0;
}

int main() {
    encryption_key_t key;
    char text[MAX_TEXT_LENGTH];
    char encrypted_text[MAX_TEXT_LENGTH];
    char decrypted_text[MAX_TEXT_LENGTH];

    printf("Enter the text to encrypt: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);
    generate_key(key.key, MAX_KEY_LENGTH);
    encrypt_text(text, &key);
    printf("Encrypted text: %s\n", text);

    strcpy(decrypted_text, text);
    decrypt_text(decrypted_text, &key);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}