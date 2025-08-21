//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define KEY_LENGTH 16
#define CHAR_BIT 8

typedef unsigned char byte;

void encrypt(byte *plaintext, byte *key) {
    int i, j;
    for (i = 0; i < strlen((const char *)plaintext); i++) {
        byte xorResult;
        for (j = 0; j < KEY_LENGTH; j++) {
            xorResult ^= plaintext[i] ^ key[j % KEY_LENGTH];
        }
        plaintext[i] = xorResult;
    }
}

void printHex(byte *buffer, int length) {
    int i;
    for (i = 0; i < length; i++) {
        printf("%.2X ", buffer[i]);
    }
    printf("\n");
}

int main(void) {
    byte plaintext[100] = "This is a secret message!";
    byte key[KEY_LENGTH] = {0x2F, 0x5E, 0x1A, 0x4D, 0x6C, 0x5B, 0xE6, 0x69,
                           0x2E, 0x73, 0x7A, 0x3B, 0x4A, 0x33, 0x1C, 0x52};

    printf("Plaintext: ");
    printHex((byte *)plaintext, strlen((const char *)plaintext));

    encrypt(plaintext, key);

    printf("Encrypted: ");
    printHex((byte *)plaintext, strlen((const char *)plaintext));

    return 0;
}

// Helper functions for string manipulation and bitwise operations
void strCopy(char *dest, const char *src) {
    int i;
    for (i = 0; src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';
}

int strLength(const char *str) {
    int len = 0;
    while (str[len] != '\0') len++;
    return len;
}