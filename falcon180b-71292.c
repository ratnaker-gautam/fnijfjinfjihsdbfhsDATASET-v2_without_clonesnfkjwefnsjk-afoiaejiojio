//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 256
#define MAX_TEXT_SIZE 1000

void generate_key(char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        char c = rand() % 26 + 'A';
        key[i] = c;
    }
    key[key_size] = '\0';
}

void encrypt(char* text, char* key) {
    int text_size = strlen(text);
    int key_size = strlen(key);

    char encrypted_text[MAX_TEXT_SIZE];
    encrypted_text[0] = '\0';

    int j = 0;
    for (int i = 0; i < text_size; i++) {
        char c = text[i];
        if (isalpha(c)) {
            char e = 'A' + ((c - 'A' + key[j % key_size]) % 26);
            encrypted_text[i] = e;
            j++;
        } else {
            encrypted_text[i] = c;
        }
    }

    printf("Encrypted text: %s\n", encrypted_text);
}

void decrypt(char* encrypted_text, char* key) {
    int encrypted_size = strlen(encrypted_text);
    int key_size = strlen(key);

    char decrypted_text[MAX_TEXT_SIZE];
    decrypted_text[0] = '\0';

    int j = 0;
    for (int i = 0; i < encrypted_size; i++) {
        char c = encrypted_text[i];
        if (isalpha(c)) {
            char d = 'A' + ((c - 'A' - key[j % key_size] + 26) % 26);
            decrypted_text[i] = d;
            j++;
        } else {
            decrypted_text[i] = c;
        }
    }

    printf("Decrypted text: %s\n", decrypted_text);
}

int main() {
    char key[MAX_KEY_SIZE];
    generate_key(key, MAX_KEY_SIZE);

    char text[MAX_TEXT_SIZE];
    printf("Enter text to encrypt: ");
    scanf("%s", text);

    encrypt(text, key);
    decrypt(text, key);

    return 0;
}