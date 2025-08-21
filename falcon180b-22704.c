//Falcon-180B DATASET v1.0 Category: Encryption ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 64
#define MAX_TEXT_SIZE 1000

void generate_key(char *key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_size] = '\0';
}

void encrypt(char *text, char *key) {
    int text_size = strlen(text);
    int key_size = strlen(key);

    char encrypted_text[MAX_TEXT_SIZE];
    encrypted_text[0] = '\0';

    for (int i = 0; i < text_size; i++) {
        char ch = toupper(text[i]);
        int index = ch - 'A';

        if (index >= 0 && index < 26) {
            encrypted_text[i] = 'A' + ((index + key_size % 26) % 26);
        } else {
            encrypted_text[i] = ch;
        }
    }

    strcat(encrypted_text, "\n");
    printf("Encrypted text: %s\n", encrypted_text);
}

int main() {
    char text[MAX_TEXT_SIZE];
    char key[MAX_KEY_SIZE];

    printf("Enter a text to encrypt:\n");
    fgets(text, MAX_TEXT_SIZE, stdin);

    printf("Enter a key:\n");
    fgets(key, MAX_KEY_SIZE, stdin);

    generate_key(key, strlen(key));

    encrypt(text, key);

    return 0;
}