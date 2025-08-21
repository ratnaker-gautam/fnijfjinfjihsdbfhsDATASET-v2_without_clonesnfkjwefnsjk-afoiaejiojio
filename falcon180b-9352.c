//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 100
#define MAX_TEXT_SIZE 1000

void generate_key(char *key, int key_size) {
    srand(time(NULL));
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[key_size] = '\0';
}

void encrypt(char *text, char *key) {
    int text_size = strlen(text);
    int key_size = strlen(key);
    char encrypted_text[MAX_TEXT_SIZE];
    int encrypted_text_size = 0;

    for (int i = 0; i < text_size; i++) {
        if (isalpha(text[i])) {
            int letter_index = tolower(text[i]) - 'a';
            int key_index = (letter_index + key_index) % 26;
            encrypted_text[encrypted_text_size++] = key[key_index];
        } else {
            encrypted_text[encrypted_text_size++] = text[i];
        }
    }
    encrypted_text[encrypted_text_size] = '\0';

    printf("Encrypted text: %s\n", encrypted_text);
}

void decrypt(char *encrypted_text, char *key) {
    int encrypted_text_size = strlen(encrypted_text);
    int key_size = strlen(key);
    char decrypted_text[MAX_TEXT_SIZE];
    int decrypted_text_size = 0;

    for (int i = 0; i < encrypted_text_size; i++) {
        if (isalpha(encrypted_text[i])) {
            int letter_index = tolower(encrypted_text[i]) - 'a';
            int key_index = (letter_index - key_index + 26) % 26;
            decrypted_text[decrypted_text_size++] = 'A' + key_index;
        } else {
            decrypted_text[decrypted_text_size++] = encrypted_text[i];
        }
    }
    decrypted_text[decrypted_text_size] = '\0';

    printf("Decrypted text: %s\n", decrypted_text);
}

int main() {
    char text[MAX_TEXT_SIZE];
    char key[MAX_KEY_SIZE];

    printf("Enter a message to encrypt: ");
    fgets(text, MAX_TEXT_SIZE, stdin);

    generate_key(key, MAX_KEY_SIZE);

    encrypt(text, key);
    decrypt(text, key);

    return 0;
}