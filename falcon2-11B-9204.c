//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 100
#define KEY_LENGTH 10

void encrypt(char *message, char *key) {
    int i, j, k, m = strlen(message);
    char output[m];

    for (i = 0; i < m; i++) {
        j = i + 1;
        k = 0;
        while (j < m && k < KEY_LENGTH) {
            k++;
            j = j + (j + 1) % KEY_LENGTH;
        }

        output[i] = message[j];
    }

    printf("Encrypted message: %s\n", output);
}

void decrypt(char *message, char *key) {
    int i, j, k, m = strlen(message);
    char output[m];

    for (i = 0; i < m; i++) {
        j = i + 1;
        k = 0;
        while (j < m && k < KEY_LENGTH) {
            k++;
            j = j - (j - 1) % KEY_LENGTH;
        }

        output[i] = message[j];
    }

    printf("Decrypted message: %s\n", output);
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[KEY_LENGTH];

    printf("Enter a message (maximum %d characters): ", MAX_MESSAGE_LENGTH);
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    printf("Enter a key (maximum %d characters): ", KEY_LENGTH);
    fgets(key, KEY_LENGTH, stdin);

    encrypt(message, key);
    decrypt(message, key);

    return 0;
}