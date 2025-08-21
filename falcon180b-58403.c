//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 32
#define MAX_TEXT_SIZE 1024
#define MAX_ENCRYPTED_SIZE (MAX_TEXT_SIZE + 16)

void generate_key(char key[MAX_KEY_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_SIZE - 1] = '\0';
}

void encrypt_text(const char text[MAX_TEXT_SIZE], const char key[MAX_KEY_SIZE], char encrypted_text[MAX_ENCRYPTED_SIZE]) {
    for (int i = 0; i < strlen(text); i++) {
        encrypted_text[i] = text[i] ^ key[i % MAX_KEY_SIZE];
    }
    encrypted_text[strlen(text)] = '\0';
}

void decrypt_text(const char encrypted_text[MAX_ENCRYPTED_SIZE], const char key[MAX_KEY_SIZE], char decrypted_text[MAX_TEXT_SIZE]) {
    for (int i = 0; i < strlen(encrypted_text); i++) {
        decrypted_text[i] = encrypted_text[i] ^ key[i % MAX_KEY_SIZE];
    }
    decrypted_text[strlen(encrypted_text)] = '\0';
}

int main() {
    char key[MAX_KEY_SIZE];
    char text[MAX_TEXT_SIZE];
    char encrypted_text[MAX_ENCRYPTED_SIZE];
    char decrypted_text[MAX_TEXT_SIZE];

    printf("Enter the text to be encrypted: ");
    fgets(text, MAX_TEXT_SIZE, stdin);

    generate_key(key);

    printf("Encrypting text...\n");
    encrypt_text(text, key, encrypted_text);

    printf("Encrypted text: %s\n", encrypted_text);

    printf("Decrypting text...\n");
    decrypt_text(encrypted_text, key, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}