//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to encrypt the message using Caesar cipher
void encrypt(char *message) {
    int length = strlen(message);
    int key = 3; // Key value for encryption
    char encrypted_message[length + 1]; // Encrypted message with space for null character
    memset(encrypted_message, 0, sizeof(encrypted_message));

    for (int i = 0; i < length; i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            encrypted_message[i] = message[i] + key;
            if (encrypted_message[i] > 'z') {
                encrypted_message[i] = encrypted_message[i] - 26;
            }
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            encrypted_message[i] = message[i] + key;
            if (encrypted_message[i] > 'Z') {
                encrypted_message[i] = encrypted_message[i] - 26;
            }
        } else {
            encrypted_message[i] = message[i];
        }
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

// Function to decrypt the message using Caesar cipher
void decrypt(char *message) {
    int length = strlen(message);
    int key = 3; // Key value for decryption
    char decrypted_message[length + 1]; // Decrypted message with space for null character
    memset(decrypted_message, 0, sizeof(decrypted_message));

    for (int i = 0; i < length; i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            decrypted_message[i] = message[i] - key;
            if (decrypted_message[i] < 'a') {
                decrypted_message[i] = decrypted_message[i] + 26;
            }
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            decrypted_message[i] = message[i] - key;
            if (decrypted_message[i] < 'A') {
                decrypted_message[i] = decrypted_message[i] + 26;
            }
        } else {
            decrypted_message[i] = message[i];
        }
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[100];
    printf("Enter the message to encrypt: ");
    scanf("%s", message);
    encrypt(message);
    decrypt(message);

    return 0;
}