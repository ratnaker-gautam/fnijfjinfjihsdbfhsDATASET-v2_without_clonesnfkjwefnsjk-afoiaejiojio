//Falcon-180B DATASET v1.0 Category: Encryption ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 256
#define MAX_TEXT_LENGTH 5000

void generate_key(char key[MAX_KEY_LENGTH]) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>?/\\";
    int i = 0;
    while (i < MAX_KEY_LENGTH) {
        key[i] = charset[rand() % strlen(charset)];
        i++;
    }
    key[i] = '\0';
}

void encrypt(char text[MAX_TEXT_LENGTH], char key[MAX_KEY_LENGTH]) {
    int i = 0, j = 0;
    while (i < strlen(text)) {
        if (isalpha(text[i])) {
            text[i] = toupper(text[i]) + (key[j] - 'A');
            j++;
            if (j >= strlen(key)) {
                j = 0;
            }
        }
        i++;
    }
}

void decrypt(char text[MAX_TEXT_LENGTH], char key[MAX_KEY_LENGTH]) {
    int i = 0, j = 0;
    while (i < strlen(text)) {
        if (isalpha(text[i])) {
            text[i] = 'A' + (text[i] - key[j] - 'A');
            j++;
            if (j >= strlen(key)) {
                j = 0;
            }
        }
        i++;
    }
}

int main() {
    char text[MAX_TEXT_LENGTH] = "Hello, world!";
    char key[MAX_KEY_LENGTH];
    generate_key(key);

    printf("Original text: %s\n", text);
    printf("Encrypted text: ");
    encrypt(text, key);
    printf("%s\n", text);
    printf("Decrypted text: ");
    decrypt(text, key);
    printf("%s\n", text);

    return 0;
}