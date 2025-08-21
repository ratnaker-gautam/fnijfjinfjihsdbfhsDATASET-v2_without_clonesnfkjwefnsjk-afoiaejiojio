//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1024

void rec_encrypt(char *message, int len, int level);
char *rec_decrypt(char *ciphertext, int level);

int main() {
    char message[] = "This is a secret message";
    int len = strlen(message);

    rec_encrypt(message, len, 5);

    char *ciphertext = rec_decrypt(message, 5);
    printf("Decrypted message: %s\n", ciphertext);

    return 0;
}

void rec_encrypt(char *message, int len, int level) {
    if (level == 0) {
        return;
    }

    for (int i = 0; i < len; i++) {
        char c = message[i];
        if (c >= 'A' && c <= 'Z') {
            c = (c - 'A') + 'a';
        } else if (c >= 'a' && c <= 'z') {
            c = (c - 'a') + 'A';
        } else if (c == ' ') {
            c = '_';
        } else {
            c = '!';
        }
        message[i] = c;
    }

    if (level > 0) {
        for (int j = 0; j < level; j++) {
            rec_encrypt(message, len, level - j);
        }
    }
}

char *rec_decrypt(char *ciphertext, int level) {
    if (level == 0) {
        return strdup(ciphertext);
    }

    char *message = malloc(strlen(ciphertext) * sizeof(char));
    int len = strlen(ciphertext);

    for (int i = 0; i < len; i++) {
        char c = ciphertext[i];
        if (c == '_') {
            c = ' ';
        } else if (c == '!') {
            c = 'a';
        } else if (c >= 'a' && c <= 'z') {
            c = c - 'a' + 'A';
        } else if (c >= 'A' && c <= 'Z') {
            c = c - 'A' + 'a';
        }
        message[i] = c;
    }

    if (level > 0) {
        for (int j = 0; j < level; j++) {
            rec_decrypt(message, level - j);
        }
    }

    return message;
}