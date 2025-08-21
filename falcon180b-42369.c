//Falcon-180B DATASET v1.0 Category: Encryption ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LENGTH 1000
#define KEY_SIZE 10

void generate_key();
void encrypt(char* text, char* key);
void decrypt(char* encrypted_text, char* key);

int main() {
    char text[MAX_LENGTH];
    char key[KEY_SIZE];
    char encrypted_text[MAX_LENGTH];

    printf("Enter the text to encrypt: ");
    fgets(text, MAX_LENGTH, stdin);

    generate_key();
    encrypt(text, key);

    printf("Encrypted text: %s\n", encrypted_text);

    printf("Enter the key to decrypt: ");
    fgets(key, KEY_SIZE, stdin);

    decrypt(encrypted_text, key);

    printf("Decrypted text: %s\n", encrypted_text);

    return 0;
}

void generate_key() {
    time_t now = time(NULL);
    srand(now);

    char key[KEY_SIZE];

    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }

    printf("Generated key: %s\n", key);
}

void encrypt(char* text, char* key) {
    int i, j;
    char encrypted_text[MAX_LENGTH];

    for (i = 0, j = 0; text[i]!= '\0'; i++) {
        if (isalpha(text[i])) {
            encrypted_text[j] = (text[i] + key[i % KEY_SIZE] - 'a' + 26) % 26 + 'a';
            j++;
        } else {
            encrypted_text[j] = text[i];
            j++;
        }
    }

    encrypted_text[j] = '\0';

    strcpy(text, encrypted_text);
}

void decrypt(char* encrypted_text, char* key) {
    int i, j;
    char decrypted_text[MAX_LENGTH];

    for (i = 0, j = 0; encrypted_text[i]!= '\0'; i++) {
        if (isalpha(encrypted_text[i])) {
            decrypted_text[j] = (encrypted_text[i] - key[i % KEY_SIZE] + 26) % 26 + 'a';
            j++;
        } else {
            decrypted_text[j] = encrypted_text[i];
            j++;
        }
    }

    decrypted_text[j] = '\0';

    strcpy(encrypted_text, decrypted_text);
}