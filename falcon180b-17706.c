//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 32
#define MAX_TEXT_SIZE 1024

// Function to encrypt the text using the key
void encrypt(char *text, char *key) {
    int key_size = strlen(key);
    int i, j;
    char encrypted_text[MAX_TEXT_SIZE];

    for (i = 0, j = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            if (isupper(text[i])) {
                encrypted_text[j++] = 'A' + ((text[i] - 'A' + key_size) % 26);
            } else {
                encrypted_text[j++] = 'a' + ((text[i] - 'a' + key_size) % 26);
            }
        } else {
            encrypted_text[j++] = text[i];
        }
    }

    encrypted_text[j] = '\0';
    printf("Encrypted text: %s\n", encrypted_text);
}

// Function to decrypt the text using the key
void decrypt(char *text, char *key) {
    int key_size = strlen(key);
    int i, j;
    char decrypted_text[MAX_TEXT_SIZE];

    for (i = 0, j = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            if (isupper(text[i])) {
                decrypted_text[j++] = 'A' + ((text[i] - 'A' - key_size + 26) % 26);
            } else {
                decrypted_text[j++] = 'a' + ((text[i] - 'a' - key_size + 26) % 26);
            }
        } else {
            decrypted_text[j++] = text[i];
        }
    }

    decrypted_text[j] = '\0';
    printf("Decrypted text: %s\n", decrypted_text);
}

int main() {
    char text[MAX_TEXT_SIZE];
    char key[MAX_KEY_SIZE];

    printf("Enter the text to be encrypted: ");
    fgets(text, MAX_TEXT_SIZE, stdin);

    printf("Enter the key: ");
    fgets(key, MAX_KEY_SIZE, stdin);

    encrypt(text, key);
    decrypt(text, key);

    return 0;
}