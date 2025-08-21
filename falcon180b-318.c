//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 20
#define MAX_TEXT_LENGTH 1000

void generate_key(char *key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_length] = '\0';
}

void encrypt(char *text, char *key, char *cipher_text) {
    int text_length = strlen(text);
    int key_length = strlen(key);
    int i = 0;
    int j = 0;
    while (i < text_length) {
        if (isalpha(text[i])) {
            if (isupper(text[i])) {
                cipher_text[j] = 'A' + ((text[i] - 'A' + key[j % key_length] - 'a') % 26) + 'a';
            } else {
                cipher_text[j] = 'a' + ((text[i] - 'a' + key[j % key_length] - 'a') % 26) + 'a';
            }
        } else {
            cipher_text[j] = text[i];
        }
        i++;
        j++;
    }
    cipher_text[j] = '\0';
}

void decrypt(char *cipher_text, char *key, char *text) {
    int cipher_text_length = strlen(cipher_text);
    int key_length = strlen(key);
    int i = 0;
    int j = 0;
    while (i < cipher_text_length) {
        if (isalpha(cipher_text[i])) {
            if (isupper(cipher_text[i])) {
                text[j] = 'A' + (((cipher_text[i] - 'A' - key[j % key_length] + 26) % 26) + 'a');
            } else {
                text[j] = 'a' + (((cipher_text[i] - 'a' - key[j % key_length] + 26) % 26) + 'a');
            }
        } else {
            text[j] = cipher_text[i];
        }
        i++;
        j++;
    }
    text[j] = '\0';
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char key[MAX_KEY_LENGTH];
    char cipher_text[MAX_TEXT_LENGTH];

    printf("Enter the text to be encrypted: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    generate_key(key, strlen(text));

    encrypt(text, key, cipher_text);

    printf("Encrypted text: %s\n", cipher_text);

    decrypt(cipher_text, key, text);

    printf("Decrypted text: %s\n", text);

    return 0;
}