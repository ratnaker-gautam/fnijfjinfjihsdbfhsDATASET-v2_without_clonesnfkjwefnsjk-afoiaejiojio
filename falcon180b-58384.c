//Falcon-180B DATASET v1.0 Category: Encryption ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_TEXT_LENGTH 256

int main() {
    char key[MAX_KEY_LENGTH];
    char text[MAX_TEXT_LENGTH];
    char encrypted_text[MAX_TEXT_LENGTH];
    char decrypted_text[MAX_TEXT_LENGTH];
    int key_length, text_length;

    // Get the key from user input
    printf("Enter the encryption key: ");
    scanf("%s", key);
    key_length = strlen(key);

    // Get the text to be encrypted from user input
    printf("Enter the text to be encrypted: ");
    scanf("%s", text);
    text_length = strlen(text);

    // Encrypt the text using the key
    encrypt(key, text, encrypted_text, key_length, text_length);

    // Print the encrypted text
    printf("Encrypted text: %s\n", encrypted_text);

    // Decrypt the encrypted text back to the original text
    decrypt(key, encrypted_text, decrypted_text, key_length);

    // Print the decrypted text
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}

void encrypt(char* key, char* text, char* encrypted_text, int key_length, int text_length) {
    int i, j;
    for (i = 0, j = 0; i < text_length; i++) {
        encrypted_text[i] = text[i] ^ key[j];
        j++;
        if (j == key_length) {
            j = 0;
        }
    }
    encrypted_text[i] = '\0';
}

void decrypt(char* key, char* encrypted_text, char* decrypted_text, int key_length) {
    int i, j;
    for (i = 0, j = 0; i < strlen(encrypted_text); i++) {
        decrypted_text[i] = encrypted_text[i] ^ key[j];
        j++;
        if (j == key_length) {
            j = 0;
        }
    }
    decrypted_text[i] = '\0';
}