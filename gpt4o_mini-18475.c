//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define SHIFT 5 // Shift value for encryption and decryption

void encrypt(char *message, char *encrypted) {
    int i;
    for (i = 0; message[i] != '\0' && i < MAX_LENGTH; i++) {
        // Shift the character and wrap around if necessary
        encrypted[i] = message[i] + SHIFT;
    }
    encrypted[i] = '\0'; // Null-terminate the string
}

void decrypt(char *encrypted, char *decrypted) {
    int i;
    for (i = 0; encrypted[i] != '\0' && i < MAX_LENGTH; i++) {
        // Shift back the character and wrap around if necessary
        decrypted[i] = encrypted[i] - SHIFT;
    }
    decrypted[i] = '\0'; // Null-terminate the string
}

int main() {
    char message[MAX_LENGTH];
    char encrypted[MAX_LENGTH];
    char decrypted[MAX_LENGTH];

    printf("Enter a message to encrypt (max %d characters): ", MAX_LENGTH - 1);
    fgets(message, MAX_LENGTH, stdin);
    
    // Remove newline character from input
    message[strcspn(message, "\n")] = '\0';

    // Encrypt the message
    encrypt(message, encrypted);
    printf("Encrypted message: %s\n", encrypted);

    // Decrypt the message
    decrypt(encrypted, decrypted);
    printf("Decrypted message: %s\n", decrypted);

    // Additional feature: Display ASCII values
    printf("\nASCII Values:\n");
    printf("Character\tASCII\n");
    for (int i = 0; message[i] != '\0' && i < MAX_LENGTH; i++) {
        printf("%c\t\t%d\n", message[i], (int)message[i]);
    }

    return 0;
}