//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define KEY_LEN 16
#define BLOCK_LEN 16

void generate_key(char *key) {
    for (int i = 0; i < KEY_LEN; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char *text, char *key, char *cipher) {
    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            int index = tolower(text[i]) - 'a';
            int shift = tolower(key[i % KEY_LEN]) - 'a';
            int result = (index + shift) % 26;
            if (isupper(text[i])) {
                result += 'A' - 'a';
            }
            cipher[i] = result;
        } else {
            cipher[i] = text[i];
        }
    }
    cipher[strlen(text)] = '\0';
}

void decrypt(char *cipher, char *key, char *text) {
    for (int i = 0; i < strlen(cipher); i++) {
        if (isalpha(cipher[i])) {
            int index = tolower(cipher[i]) - 'a';
            int shift = tolower(key[i % KEY_LEN]) - 'a';
            int result = (index - shift + 26) % 26;
            if (isupper(cipher[i])) {
                result += 'A' - 'a';
            }
            text[i] = result;
        } else {
            text[i] = cipher[i];
        }
    }
    text[strlen(cipher)] = '\0';
}

int main() {
    char key[KEY_LEN];
    generate_key(key);
    printf("Key: %s\n", key);

    char text[100];
    printf("Enter the text to be encrypted: ");
    fgets(text, 100, stdin);

    char cipher[100];
    encrypt(text, key, cipher);
    printf("Encrypted text: %s\n", cipher);

    char decrypted[100];
    decrypt(cipher, key, decrypted);
    printf("Decrypted text: %s\n", decrypted);

    return 0;
}