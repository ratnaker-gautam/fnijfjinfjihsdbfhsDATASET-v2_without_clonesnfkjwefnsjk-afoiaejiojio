//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to encrypt a string
void encrypt(char* str) {
    // Get the length of the string
    int len = strlen(str);

    // Create a buffer to hold the encrypted string
    char encrypted[len + 1];

    // Initialize the encrypted string to NULL
    memset(encrypted, 0, len + 1);

    // Iterate through each character in the string
    for (int i = 0; i < len; i++) {
        // Get the ASCII value of the character
        int ascii = (int)str[i];

        // Encrypt the character using a simple XOR operation
        ascii ^= (int)'a';

        // Convert the encrypted ASCII value back to a character
        char encrypted_char = (char)ascii;

        // Append the encrypted character to the encrypted string
        encrypted[i] = encrypted_char;
    }

    // Print the encrypted string
    printf("Encrypted string: %s\n", encrypted);
}

// Function to decrypt a string
void decrypt(char* str) {
    // Get the length of the string
    int len = strlen(str);

    // Create a buffer to hold the decrypted string
    char decrypted[len + 1];

    // Initialize the decrypted string to NULL
    memset(decrypted, 0, len + 1);

    // Iterate through each character in the string
    for (int i = 0; i < len; i++) {
        // Get the ASCII value of the character
        int ascii = (int)str[i];

        // Decrypt the character using a simple XOR operation
        ascii ^= (int)'a';

        // Convert the decrypted ASCII value back to a character
        char decrypted_char = (char)ascii;

        // Append the decrypted character to the decrypted string
        decrypted[i] = decrypted_char;
    }

    // Print the decrypted string
    printf("Decrypted string: %s\n", decrypted);
}

int main() {
    // Get the plaintext string from the user
    printf("Enter a string to encrypt:\n");
    char plaintext[100];
    fgets(plaintext, sizeof(plaintext), stdin);

    // Remove the newline character from the end of the string
    plaintext[strcspn(plaintext, "\n")] = '\0';

    // Call the encryption function
    encrypt(plaintext);

    // Get the encrypted string from the user
    printf("Enter a string to decrypt:\n");
    char encrypted[100];
    fgets(encrypted, sizeof(encrypted), stdin);

    // Remove the newline character from the end of the string
    encrypted[strcspn(encrypted, "\n")] = '\0';

    // Call the decryption function
    decrypt(encrypted);

    return 0;
}