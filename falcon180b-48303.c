//Falcon-180B DATASET v1.0 Category: Encryption ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

void shift_chars(char* message, int shift) {
    int i = 0;
    while (message[i]) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (message[i] - 'A' + shift) % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' + shift) % 26 + 'a';
            }
        }
        i++;
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    // Get message from user
    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Get key from user
    printf("Enter encryption key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    // Encrypt message using Caesar cipher
    int key_length = strlen(key);
    int i = 0;
    while (message[i]) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (message[i] - 'A' + key_length) % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' + key_length) % 26 + 'a';
            }
        }
        i++;
    }

    // Print encrypted message
    printf("Encrypted message: %s\n", message);

    return 0;
}