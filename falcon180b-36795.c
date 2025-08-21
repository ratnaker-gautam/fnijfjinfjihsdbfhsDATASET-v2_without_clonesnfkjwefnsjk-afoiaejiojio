//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000

char text[MAX_SIZE];
char *key = "secret";

void encrypt(char *text) {
    int i = 0, j = 0;
    while (text[i]) {
        if (isalpha(text[i])) {
            if (isupper(text[i])) {
                text[i] = (text[i] - 65 + 13) % 26 + 65;
            } else {
                text[i] = (text[i] - 97 + 13) % 26 + 97;
            }
        }
        i++;
    }
}

void decrypt(char *text) {
    int i = 0, j = 0;
    while (text[i]) {
        if (isalpha(text[i])) {
            if (isupper(text[i])) {
                text[i] = (text[i] - 65 - 13) % 26 + 65;
            } else {
                text[i] = (text[i] - 97 - 13) % 26 + 97;
            }
        }
        i++;
    }
}

int main() {
    printf("Enter a message to encrypt: ");
    fgets(text, MAX_SIZE, stdin);

    encrypt(text);
    printf("Encrypted message: %s\n", text);

    decrypt(text);
    printf("Decrypted message: %s\n", text);

    return 0;
}