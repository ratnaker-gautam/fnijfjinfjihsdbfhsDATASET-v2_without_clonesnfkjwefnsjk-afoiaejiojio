//Falcon2-11B DATASET v1.0 Category: Encryption ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to convert a character to uppercase
char to_upper(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - ('a' - 'A');
    } else {
        return c;
    }
}

// Function to convert a character to lowercase
char to_lower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - ('A' - 'a');
    } else {
        return c;
    }
}

// Function to encrypt a message using a substitution cipher
void encrypt(char* message, int* key) {
    int length = strlen(message);
    int i, j;

    for (i = 0; i < length; i++) {
        message[i] = to_upper(message[i]);

        if (isalpha(message[i])) {
            j = (message[i] - 'A');

            if (j >= 26) {
                j -= 26;
            } else if (j < 0) {
                j += 26;
            }

            message[i] = j + 'A';
        }
    }

    // Display the encrypted message
    printf("Encrypted message: %s\n", message);
}

// Function to decrypt a message using a substitution cipher
void decrypt(char* message, int* key) {
    int length = strlen(message);
    int i, j;

    for (i = 0; i < length; i++) {
        message[i] = to_lower(message[i]);

        if (isalpha(message[i])) {
            j = (message[i] - 'A');

            if (j >= 26) {
                j -= 26;
            } else if (j < 0) {
                j += 26;
            }

            message[i] = j + 'a';
        }
    }

    // Display the decrypted message
    printf("Decrypted message: %s\n", message);
}

int main() {
    char message[100];
    int key = 3;

    printf("Enter a message to encrypt (or press Enter to quit):\n");
    fgets(message, sizeof(message), stdin);

    if (strlen(message) > 0) {
        encrypt(message, &key);
    }

    printf("Enter a message to decrypt (or press Enter to quit):\n");
    fgets(message, sizeof(message), stdin);

    if (strlen(message) > 0) {
        decrypt(message, &key);
    }

    return 0;
}