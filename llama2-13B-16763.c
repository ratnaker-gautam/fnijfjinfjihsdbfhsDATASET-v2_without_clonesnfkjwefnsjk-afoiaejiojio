//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1024

void encrypt(char *message, int key);
void decrypt(char *message, int key);

int main() {
    char message[] = "Hello, World!";
    int key = 12345;

    encrypt(message, key);
    decrypt(message, key);

    return 0;
}

void encrypt(char *message, int key) {
    int i, j;
    char c;

    for (i = 0; message[i] != '\0'; i++) {
        c = message[i];
        if (c >= 'a' && c <= 'z') {
            c = (c + key) % 26;
            if (c == 'z') {
                c = 'a';
            } else if (c == 'z') {
                c = 'z';
            }
        } else if (c >= 'A' && c <= 'Z') {
            c = (c + key) % 26;
            if (c == 'Z') {
                c = 'A';
            } else if (c == 'Z') {
                c = 'Z';
            }
        }
        message[i] = c;
    }
}

void decrypt(char *message, int key) {
    int i, j;
    char c;

    for (i = 0; message[i] != '\0'; i++) {
        c = message[i];
        if (c >= 'a' && c <= 'z') {
            c = (c - key) % 26;
            if (c == 'a') {
                c = 'z';
            } else if (c == 'a') {
                c = 'a';
            }
        } else if (c >= 'A' && c <= 'Z') {
            c = (c - key) % 26;
            if (c == 'A') {
                c = 'Z';
            } else if (c == 'A') {
                c = 'A';
            }
        }
        message[i] = c;
    }
}