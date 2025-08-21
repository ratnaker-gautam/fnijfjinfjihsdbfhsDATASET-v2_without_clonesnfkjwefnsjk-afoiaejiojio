//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_SIZE 1024

void generate_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_SIZE] = '\0';
}

void encrypt(char *text, char *key) {
    int i, j;
    for (i = 0, j = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            text[i] = (tolower(text[i]) - 97 + key[j] - 97) % 26 + 97;
            j = (j + 1) % MAX_KEY_SIZE;
        } else {
            text[i] = text[i];
        }
    }
}

void decrypt(char *text, char *key) {
    int i, j;
    for (i = 0, j = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            text[i] = (text[i] - 97 - key[j] + 26) % 26 + 97;
            j = (j + 1) % MAX_KEY_SIZE;
        } else {
            text[i] = text[i];
        }
    }
}

int main() {
    char text[1024];
    char key[MAX_KEY_SIZE];
    srand(time(NULL));
    generate_key(key);

    printf("Enter a message to encrypt: ");
    fgets(text, sizeof(text), stdin);

    encrypt(text, key);

    printf("Encrypted message: %s\n", text);

    decrypt(text, key);

    printf("Decrypted message: %s\n", text);

    return 0;
}