//Falcon-180B DATASET v1.0 Category: Encryption ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_TEXT_LENGTH 1000

void generate_key(char *key, int length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]\:;?><,./-=";
    int i, j;
    for (i = 0; i < length; i++) {
        j = rand() % strlen(charset);
        key[i] = charset[j];
    }
    key[length] = '\0';
}

void encrypt(char *text, char *key, char *encrypted_text) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            encrypted_text[j++] = (char) ((int) text[i] + (int) key[i % strlen(key)] % 26);
        } else {
            encrypted_text[j++] = text[i];
        }
    }
    encrypted_text[j] = '\0';
}

void decrypt(char *encrypted_text, char *key, char *decrypted_text) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(encrypted_text); i++) {
        if (isalpha(encrypted_text[i])) {
            decrypted_text[j++] = (char) ((int) encrypted_text[i] - (int) key[i % strlen(key)] % 26 + 'A');
        } else {
            decrypted_text[j++] = encrypted_text[i];
        }
    }
    decrypted_text[j] = '\0';
}

int main() {
    char key[MAX_KEY_LENGTH];
    generate_key(key, rand() % MAX_KEY_LENGTH + 1);

    char text[MAX_TEXT_LENGTH];
    printf("Enter a message to encrypt: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    char encrypted_text[MAX_TEXT_LENGTH];
    encrypt(text, key, encrypted_text);

    printf("Encrypted message: %s\n", encrypted_text);

    char decrypted_text[MAX_TEXT_LENGTH];
    decrypt(encrypted_text, key, decrypted_text);

    printf("Decrypted message: %s\n", decrypted_text);

    return 0;
}