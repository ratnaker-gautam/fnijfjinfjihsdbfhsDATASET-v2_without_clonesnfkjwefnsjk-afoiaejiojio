//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

// Function to encrypt a message
void encrypt(char *message, int key) {
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = message[i] + key;
    }
}

// Function to decrypt a message
void decrypt(char *message, int key) {
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = message[i] - key;
    }
}

// A tale told by heart, where shadows speak
void romeo_and_juliet_encryption() {
    char message[256];
    int key = 3; // A secret key, not to be revealed

    printf("Oh dear Juliet, write thy message to Romeo:\n");
    fgets(message, sizeof(message), stdin);

    // Remove trailing newline character
    message[strcspn(message, "\n")] = 0;

    printf("\nTo be or not to be, encrypted it shall be...\n");
    encrypt(message, key);
    printf("Encrypted Message: %s\n", message);

    printf("\nBut wait! The truth must be revealed...\n");
    decrypt(message, key);
    printf("Decrypted Message: %s\n", message);
}

// A gentle reminder of love with a bit of humor
void declare_love() {
    printf("Romeo: \"But soft! What light through yonder window breaks?\"\n");
    printf("Juliet: \"O Romeo, Romeo! Wherefore art thou Romeo?\"\n");
    printf("Romeo: \"I love thee, Juliet! My heart doth sing!\"\n");
}

int main() {
    // The star-crossed lovers declare their love
    declare_love();
    
    // They embark on their secret journey with encryption
    romeo_and_juliet_encryption();

    printf("\nThus ends our tale, a message encrypted, a heart decrypted.\n");
    return 0;
}