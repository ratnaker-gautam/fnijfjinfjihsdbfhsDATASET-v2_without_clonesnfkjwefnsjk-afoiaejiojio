//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ROT13_KEY (13)

void rot13_encrypt(char *input, char *output) {
    int i;
    for (i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (isalpha(c)) {
            if (isupper(c)) {
                c = (c - 'A' + ROT13_KEY) % 26 + 'A';
            } else {
                c = (c - 'a' + ROT13_KEY) % 26 + 'a';
            }
        }
        output[i] = c;
    }
    output[i] = '\0';
}

void rot13_decrypt(char *input, char *output) {
    int i;
    for (i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (isalpha(c)) {
            if (isupper(c)) {
                c = (c - 'A' - ROT13_KEY + 26) % 26 + 'A';
            } else {
                c = (c - 'a' - ROT13_KEY + 26) % 26 + 'a';
            }
        }
        output[i] = c;
    }
    output[i] = '\0';
}

int main() {
    char input[1024];
    char output[1024];

    printf("Enter the text to encrypt: ");
    fgets(input, 1024, stdin);

    rot13_encrypt(input, output);

    printf("Encrypted text: %s\n", output);

    printf("Enter the encrypted text to decrypt: ");
    fgets(input, 1024, stdin);

    rot13_decrypt(input, output);

    printf("Decrypted text: %s\n", output);

    return 0;
}