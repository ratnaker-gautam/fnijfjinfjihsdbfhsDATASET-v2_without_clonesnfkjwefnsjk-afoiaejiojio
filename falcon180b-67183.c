//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 128
#define MAX_TEXT_LENGTH 1000

// Function to generate a random key
void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = 'A' + rand() % 26;
    }
    key[length] = '\0';
}

// Function to encrypt the text using the key
void encrypt(char* text, char* key) {
    int text_length = strlen(text);
    int key_length = strlen(key);
    char encrypted_text[MAX_TEXT_LENGTH] = {0};

    int j = 0;
    for (int i = 0; i < text_length; i++) {
        char c = toupper(text[i]);
        if (c >= 'A' && c <= 'Z') {
            c = 'A' + (c - 'A' + key_length) % 26;
        }
        encrypted_text[j++] = c;
    }

    strcpy(text, encrypted_text);
}

// Function to decrypt the text using the key
void decrypt(char* text, char* key) {
    int text_length = strlen(text);
    int key_length = strlen(key);
    char decrypted_text[MAX_TEXT_LENGTH] = {0};

    int j = 0;
    for (int i = 0; i < text_length; i++) {
        char c = toupper(text[i]);
        if (c >= 'A' && c <= 'Z') {
            c = 'A' + (c - 'A' - key_length + 26) % 26;
        }
        decrypted_text[j++] = c;
    }

    strcpy(text, decrypted_text);
}

// Main function to run the program
int main() {
    char text[MAX_TEXT_LENGTH] = {0};
    char key[MAX_KEY_LENGTH] = {0};

    // Get the text from the user
    printf("Enter the text to encrypt: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Generate a random key
    generate_key(key, rand() % MAX_KEY_LENGTH + 1);

    // Encrypt the text using the key
    printf("Encrypted text: %s\n", text);
    encrypt(text, key);
    printf("Encrypted key: %s\n", key);

    // Decrypt the text using the key
    decrypt(text, key);
    printf("Decrypted text: %s\n", text);

    return 0;
}