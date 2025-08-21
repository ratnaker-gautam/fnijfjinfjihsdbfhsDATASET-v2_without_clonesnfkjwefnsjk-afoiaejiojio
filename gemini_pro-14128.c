//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 2D array for storing the cipher matrix
int cipher[26][26];

// Function to generate a random cipher matrix
void generate_cipher() {
    int i, j;
    for (i = 0; i < 26; i++) {
        for (j = 0; j < 26; j++) {
            cipher[i][j] = rand() % 26;
        }
    }
}

// Function to encrypt a message using the cipher matrix
char *encrypt(char *message) {
    int i, j, k, message_length;
    char *encrypted_message;

    // Get the length of the message
    message_length = strlen(message);

    // Allocate memory for the encrypted message
    encrypted_message = (char *)malloc(message_length + 1);

    // Encrypt the message
    for (i = 0; i < message_length; i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            k = message[i] - 'a';
            for (j = 0; j < 26; j++) {
                encrypted_message[i] = 'a' + (cipher[k][j] + (message[i] - 'a')) % 26;
            }
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            k = message[i] - 'A';
            for (j = 0; j < 26; j++) {
                encrypted_message[i] = 'A' + (cipher[k][j] + (message[i] - 'A')) % 26;
            }
        } else {
            encrypted_message[i] = message[i];
        }
    }

    // Append the null terminator to the encrypted message
    encrypted_message[message_length] = '\0';

    return encrypted_message;
}

// Function to decrypt a message using the cipher matrix
char *decrypt(char *encrypted_message) {
    int i, j, k, encrypted_message_length;
    char *decrypted_message;

    // Get the length of the encrypted message
    encrypted_message_length = strlen(encrypted_message);

    // Allocate memory for the decrypted message
    decrypted_message = (char *)malloc(encrypted_message_length + 1);

    // Decrypt the message
    for (i = 0; i < encrypted_message_length; i++) {
        if (encrypted_message[i] >= 'a' && encrypted_message[i] <= 'z') {
            k = encrypted_message[i] - 'a';
            for (j = 0; j < 26; j++) {
                decrypted_message[i] = 'a' + ((cipher[k][j] - (encrypted_message[i] - 'a')) + 26) % 26;
            }
        } else if (encrypted_message[i] >= 'A' && encrypted_message[i] <= 'Z') {
            k = encrypted_message[i] - 'A';
            for (j = 0; j < 26; j++) {
                decrypted_message[i] = 'A' + ((cipher[k][j] - (encrypted_message[i] - 'A')) + 26) % 26;
            }
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }

    // Append the null terminator to the decrypted message
    decrypted_message[encrypted_message_length] = '\0';

    return decrypted_message;
}

// Main function
int main() {
    // Generate a random cipher matrix
    generate_cipher();

    // Get the message to be encrypted
    char message[100];
    printf("Enter the message to be encrypted: ");
    gets(message);

    // Encrypt the message
    char *encrypted_message = encrypt(message);

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the encrypted message
    char *decrypted_message = decrypt(encrypted_message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}