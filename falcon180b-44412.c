//Falcon-180B DATASET v1.0 Category: Encryption ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 256

void generate_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_LENGTH - 1] = '\0'; // add null terminator
}

void encrypt(char *message, char *key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'a' + (key[j] - 'a')) % 26 + 'a';
            j = (j + 1) % MAX_KEY_LENGTH;
        }
    }
}

void decrypt(char *ciphertext, char *key) {
    int i, j;
    for (i = 0, j = 0; ciphertext[i]!= '\0'; i++) {
        if (isalpha(ciphertext[i])) {
            ciphertext[i] = (ciphertext[i] - 'a' - (key[j] - 'a') + 26) % 26 + 'a';
            j = (j + 1) % MAX_KEY_LENGTH;
        }
    }
}

int main() {
    char message[1000], key[MAX_KEY_LENGTH];
    int length;

    // get message from user
    printf("Enter message to encrypt: ");
    fgets(message, 1000, stdin);
    length = strlen(message);

    // generate random key
    generate_key(key);

    // encrypt message
    encrypt(message, key);

    // print encrypted message
    printf("Encrypted message: %s\n", message);

    // decrypt message
    decrypt(message, key);

    // print decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}