//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1000

void encrypt(char* message, char* key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++, j++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = 'A' + ((message[i] - 'A') + (key[j] - 'A')) % 26;
            } else {
                message[i] = 'a' + ((message[i] - 'a') + (key[j] - 'a')) % 26;
            }
        } else {
            message[i] = message[i];
        }
    }
}

void decrypt(char* message, char* key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++, j++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = 'A' + ((message[i] - 'A' - (key[j] - 'A')) % 26 + 26) % 26;
            } else {
                message[i] = 'a' + ((message[i] - 'a' - (key[j] - 'a')) % 26 + 26) % 26;
            }
        } else {
            message[i] = message[i];
        }
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';

    printf("Enter key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);
    key[strcspn(key, "\n")] = '\0';

    encrypt(message, key);
    printf("Encrypted message: %s\n", message);

    decrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}