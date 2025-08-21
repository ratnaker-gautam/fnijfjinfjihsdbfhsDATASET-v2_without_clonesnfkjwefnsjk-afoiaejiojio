//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: decentralized
#include <stdio.h>
#include <string.h>

// Encrypt a message using the Caesar cipher with a shift of 3
void encrypt(char* message, int shift) {
    int length = strlen(message);
    for (int i = 0; i < length; i++) {
        char c = message[i];
        if (c >= 'a' && c <= 'z') {
            c = c + shift - 'a';
            if (c > 'z') {
                c -= 26;
            }
        } else if (c >= 'A' && c <= 'Z') {
            c = c + shift - 'A';
            if (c > 'Z') {
                c -= 26;
            }
        }
        message[i] = c;
    }
}

// Decrypt a message using the Caesar cipher with a shift of 3
void decrypt(char* message, int shift) {
    int length = strlen(message);
    for (int i = 0; i < length; i++) {
        char c = message[i];
        if (c >= 'a' && c <= 'z') {
            c = c - shift - 'a';
            if (c < 'a') {
                c += 26;
            }
        } else if (c >= 'A' && c <= 'Z') {
            c = c - shift - 'A';
            if (c < 'A') {
                c += 26;
            }
        }
        message[i] = c;
    }
}

int main() {
    char message[100];
    int shift = 3;

    printf("Enter the message: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove newline character if present

    // Encrypt the message
    encrypt(message, shift);

    // Decrypt the message
    decrypt(message, shift);

    printf("Encrypted message: %s\n", message);
    printf("Decrypted message: %s\n", message);

    return 0;
}