//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

void encrypt(char *input, char *output) {
    int len = strlen(input);
    int i, j;
    for (i = 0; i < len; i++) {
        if (isupper(input[i])) {
            output[i] = input[i] + 13;
        } else if (islower(input[i])) {
            output[i] = input[i] + 7;
        } else {
            output[i] = input[i];
        }
    }
    output[len] = '\0';
}

void decrypt(char *input, char *output) {
    int len = strlen(input);
    int i, j;
    for (i = 0; i < len; i++) {
        if (isupper(input[i])) {
            output[i] = input[i] - 13;
        } else if (islower(input[i])) {
            output[i] = input[i] - 7;
        } else {
            output[i] = input[i];
        }
    }
    output[len] = '\0';
}

int main() {
    char input[MAX_LEN];
    char output[MAX_LEN];
    printf("Enter the message to encrypt: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';
    printf("Enter the message to decrypt: ");
    fgets(output, sizeof(output), stdin);
    output[strcspn(output, "\n")] = '\0';

    encrypt(input, output);
    printf("Encrypted message: %s\n", output);

    decrypt(input, output);
    printf("Decrypted message: %s\n", output);

    return 0;
}