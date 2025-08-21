//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY_LENGTH 16

int main() {
    char message[1000];
    char key[KEY_LENGTH];
    char encrypted_message[1000];
    char decrypted_message[1000];
    int i, j, k, n;

    // Get message from user
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    // Get key from user
    printf("Enter key: ");
    fgets(key, sizeof(key), stdin);

    // Remove newline character from key
    key[strcspn(key, "\n")] = '\0';

    // Encrypt message using Caesar cipher
    n = strlen(message);
    for (i = 0; i < n; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                encrypted_message[i] = message[i] + ((int)key[i % KEY_LENGTH] - 65);
            }
            else {
                encrypted_message[i] = message[i] + ((int)key[i % KEY_LENGTH] - 97);
            }
        }
        else {
            encrypted_message[i] = message[i];
        }
    }

    // Print encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt message using Caesar cipher
    n = strlen(encrypted_message);
    for (i = 0; i < n; i++) {
        if (isalpha(encrypted_message[i])) {
            if (isupper(encrypted_message[i])) {
                decrypted_message[i] = encrypted_message[i] - ((int)key[i % KEY_LENGTH] - 65);
            }
            else {
                decrypted_message[i] = encrypted_message[i] - ((int)key[i % KEY_LENGTH] - 97);
            }
        }
        else {
            decrypted_message[i] = encrypted_message[i];
        }
    }

    // Print decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}