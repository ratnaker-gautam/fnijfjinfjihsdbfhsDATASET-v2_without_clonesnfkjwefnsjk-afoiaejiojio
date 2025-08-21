//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 256
#define SHIFT 4

// Function Declarations
void encrypt(char *message, char *encrypted);
void decrypt(char *encrypted, char *decrypted);
void display(const char *msg, const char *content);

int main() {
    char message[BUFFER_SIZE];
    char encrypted[BUFFER_SIZE];
    char decrypted[BUFFER_SIZE];

    // Welcome Message
    printf("==== Welcome to Cryptic Cipher ====\n");
    
    // Input Original Message
    printf("Enter the message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0; // Remove trailing newline

    // Encrypt Message
    encrypt(message, encrypted);
    display("Encrypted Message", encrypted);
    
    // Decrypt Message
    decrypt(encrypted, decrypted);
    display("Decrypted Message", decrypted);

    return 0;
}

void encrypt(char *message, char *encrypted) {
    int i;
    for (i = 0; message[i] != '\0' && i < BUFFER_SIZE; i++) {
        encrypted[i] = message[i] + SHIFT; // Shift each character
    }
    encrypted[i] = '\0'; // Null-terminate the string
}

void decrypt(char *encrypted, char *decrypted) {
    int i;
    for (i = 0; encrypted[i] != '\0' && i < BUFFER_SIZE; i++) {
        decrypted[i] = encrypted[i] - SHIFT; // Shift back each character
    }
    decrypted[i] = '\0'; // Null-terminate the string
}

void display(const char *msg, const char *content) {
    printf("%s: %s\n", msg, content);
}