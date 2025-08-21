//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY "mysecretkey" // Change this to a unique key for better encryption

void encrypt(char *message, char *encrypted_message) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            int shift = c - 'a';
            encrypted_message[j++] = (c = (c + shift * 2 - 2) % 26 + 'a');
        } else {
            encrypted_message[j++] = c;
        }
    }
    encrypted_message[j] = '\0';
}

void decrypt(char *encrypted_message, char *message) {
    int i, j;
    for (i = 0, j = 0; encrypted_message[i]!= '\0'; i++) {
        char c = encrypted_message[i];
        if (isalpha(c)) {
            int shift = (c - 'a' - 2) % 26;
            if (shift < 0) {
                shift += 26;
            }
            message[j++] = (c = (c - shift * 2) % 26 + 'a');
        } else {
            message[j++] = c;
        }
    }
    message[j] = '\0';
}

int main() {
    char message[1000];
    char encrypted_message[1000];
    char decrypted_message[1000];

    printf("Enter a message to encrypt: ");
    fgets(message, sizeof(message), stdin);

    encrypt(message, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(encrypted_message, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}