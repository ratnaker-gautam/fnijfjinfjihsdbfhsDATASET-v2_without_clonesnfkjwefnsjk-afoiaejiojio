//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_TEXT_SIZE 1024

void encrypt(char* key, char* text, char* encrypted_text);
void decrypt(char* key, char* encrypted_text, char* decrypted_text);

int main() {
    char key[MAX_KEY_SIZE + 1] = "mysecretkey123456";
    char text[MAX_TEXT_SIZE + 1] = "Hello, world!";
    char encrypted_text[MAX_TEXT_SIZE + 1];
    char decrypted_text[MAX_TEXT_SIZE + 1];

    printf("Plaintext: %s\n", text);
    encrypt(key, text, encrypted_text);
    printf("Encrypted text: %s\n", encrypted_text);
    decrypt(key, encrypted_text, decrypted_text);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}

void encrypt(char* key, char* text, char* encrypted_text) {
    int i, j, k;
    char temp_key[MAX_KEY_SIZE + 1];
    for (i = 0; i < strlen(key); i++) {
        temp_key[i] = tolower(key[i]);
    }
    int key_index = 0;

    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            encrypted_text[i] = (char) ((int) text[i] + (int) temp_key[key_index % strlen(temp_key)] - 97);
            key_index++;
        } else {
            encrypted_text[i] = text[i];
        }
    }
}

void decrypt(char* key, char* encrypted_text, char* decrypted_text) {
    int i, j, k;
    char temp_key[MAX_KEY_SIZE + 1];
    for (i = 0; i < strlen(key); i++) {
        temp_key[i] = tolower(key[i]);
    }
    int key_index = 0;

    for (i = 0; i < strlen(encrypted_text); i++) {
        if (isalpha(encrypted_text[i])) {
            decrypted_text[i] = (char) ((int) encrypted_text[i] - (int) temp_key[key_index % strlen(temp_key)] + 97);
            key_index++;
        } else {
            decrypted_text[i] = encrypted_text[i];
        }
    }
}