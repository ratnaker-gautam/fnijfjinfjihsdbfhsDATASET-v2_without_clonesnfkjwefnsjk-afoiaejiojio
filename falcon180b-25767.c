//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 16
#define MAX_TEXT_SIZE 1000

// Function to generate a random key
void generate_key(char* key, int size) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]\:;?><,./-=";
    int charset_size = strlen(charset);
    for (int i = 0; i < size; i++) {
        key[i] = charset[rand() % charset_size];
    }
    key[size] = '\0';
}

// Function to encrypt the text
void encrypt(char* text, char* key, char* result) {
    int text_length = strlen(text);
    int key_length = strlen(key);
    int result_index = 0;
    for (int i = 0; i < text_length; i++) {
        char c = text[i];
        if (isalpha(c)) {
            c = tolower(c);
            c = (c + key[i % key_length]) % 26 + 'a';
        }
        result[result_index++] = c;
    }
    result[result_index] = '\0';
}

// Function to decrypt the text
void decrypt(char* text, char* key, char* result) {
    int text_length = strlen(text);
    int key_length = strlen(key);
    int result_index = 0;
    for (int i = 0; i < text_length; i++) {
        char c = text[i];
        if (isalpha(c)) {
            c = tolower(c);
            c = (c - key[i % key_length] + 26) % 26 + 'a';
        }
        result[result_index++] = c;
    }
    result[result_index] = '\0';
}

int main() {
    char key[MAX_KEY_SIZE];
    generate_key(key, rand() % MAX_KEY_SIZE + 1);
    printf("Key: %s\n", key);

    char text[MAX_TEXT_SIZE];
    printf("Enter the text to be encrypted: ");
    fgets(text, MAX_TEXT_SIZE, stdin);

    char encrypted_text[MAX_TEXT_SIZE];
    encrypt(text, key, encrypted_text);
    printf("Encrypted text: %s\n", encrypted_text);

    char decrypted_text[MAX_TEXT_SIZE];
    decrypt(encrypted_text, key, decrypted_text);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}