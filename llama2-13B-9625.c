//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: recursive
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 1024

void encrypt(char *message, int key);
void decrypt(char *message, int key);

int main() {
    char message[] = "Hello, World!";
    int key = 12345;

    encrypt(message, key);
    printf("Encrypted message: %s\n", message);

    decrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}

void encrypt(char *message, int key) {
    int i, j;
    char c, d;

    for (i = 0; message[i] != '\0'; i++) {
        c = message[i];
        d = (c + key) % 26;
        message[i] = d;

        if (d == 'Z') {
            d = 'A';
        } else if (d == 'a') {
            d = 'A';
        } else if (d == 'Z') {
            d = 'z';
        }

        message[i] = d;
    }
}

void decrypt(char *message, int key) {
    int i, j;
    char c, d;

    for (i = 0; message[i] != '\0'; i++) {
        c = message[i];
        d = (c - key) % 26;
        message[i] = d;

        if (d == 'a') {
            d = 'A';
        } else if (d == 'z') {
            d = 'Z';
        } else if (d == 'A') {
            d = 'a';
        }

        message[i] = d;
    }
}