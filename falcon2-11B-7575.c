//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Function to encrypt a string using a simple substitution cipher
void encrypt(char* str) {
    int key = (int)time(NULL) % 26;
    int len = strlen(str);

    for (int i = 0; i < len; i++) {
        char c = str[i];
        if (c >= 'a' && c <= 'z') {
            c += key;
            if (c > 'z') {
                c = c % 26 + 'a';
            }
        } else if (c >= 'A' && c <= 'Z') {
            c += key;
            if (c > 'Z') {
                c = c % 26 + 'A';
            }
        }
        str[i] = c;
    }
}

// Function to decrypt an encrypted string
void decrypt(char* str) {
    int key = (int)time(NULL) % 26;
    int len = strlen(str);

    for (int i = 0; i < len; i++) {
        char c = str[i];
        if (c >= 'a' && c <= 'z') {
            c -= key;
            if (c < 'a') {
                c = c + 26;
            }
        } else if (c >= 'A' && c <= 'Z') {
            c -= key;
            if (c < 'A') {
                c = c + 26;
            }
        }
        str[i] = c;
    }
}

int main() {
    char str[100];
    printf("Enter a string to encrypt: ");
    fgets(str, sizeof(str), stdin);

    encrypt(str);
    printf("Encrypted string: %s\n", str);

    decrypt(str);
    printf("Decrypted string: %s\n", str);

    return 0;
}