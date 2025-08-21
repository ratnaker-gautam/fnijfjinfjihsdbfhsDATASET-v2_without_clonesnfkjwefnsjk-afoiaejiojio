//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "mysecretkey"
#define KEY_LENGTH 12

void encrypt(char* input, char* output) {
    int i, j;
    char key[KEY_LENGTH];
    strcpy(key, KEY);

    for (i = 0, j = 0; input[i]!= '\0'; i++) {
        char c = input[i];
        if (isalpha(c)) {
            c = (c - 'a' + 13) % 26 + 'a';
        } else if (isdigit(c)) {
            c = (c - '0' + 5) % 10 + '0';
        }

        output[j++] = c;
    }

    output[j] = '\0';
}

void decrypt(char* input, char* output) {
    int i, j;
    char key[KEY_LENGTH];
    strcpy(key, KEY);

    for (i = 0, j = 0; input[i]!= '\0'; i++) {
        char c = input[i];
        if (isalpha(c)) {
            c = (c - 'a' - 13 + 26) % 26 + 'a';
        } else if (isdigit(c)) {
            c = (c - '0' - 5 + 10) % 10 + '0';
        }

        output[j++] = c;
    }

    output[j] = '\0';
}

int main() {
    char input[100];
    char output[200];

    printf("Enter a message to encrypt: ");
    fgets(input, 100, stdin);

    encrypt(input, output);

    printf("Encrypted message: %s\n", output);

    decrypt(output, input);

    printf("Decrypted message: %s\n", input);

    return 0;
}