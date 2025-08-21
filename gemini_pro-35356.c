//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to encrypt a message using the Caesar cipher
char *encrypt_caesar(char *message, int key) {
    // Allocate memory for the encrypted message
    char *encrypted = malloc(strlen(message) + 1);

    // Encrypt each character in the message
    for (int i = 0; i < strlen(message); i++) {
        // Get the ASCII value of the character
        int ascii = (int)message[i];

        // Encrypt the character by shifting it by the key
        ascii += key;

        // Check if the encrypted character is outside the range of printable ASCII characters
        if (ascii < 32 || ascii > 126) {
            // Wrap the encrypted character back into the range of printable ASCII characters
            ascii -= 95;
        }

        // Convert the encrypted ASCII value back to a character
        encrypted[i] = (char)ascii;
    }

    // Add a null terminator to the end of the encrypted message
    encrypted[strlen(message)] = '\0';

    // Return the encrypted message
    return encrypted;
}

// Function to decrypt a message using the Caesar cipher
char *decrypt_caesar(char *message, int key) {
    // Allocate memory for the decrypted message
    char *decrypted = malloc(strlen(message) + 1);

    // Decrypt each character in the message
    for (int i = 0; i < strlen(message); i++) {
        // Get the ASCII value of the character
        int ascii = (int)message[i];

        // Decrypt the character by shifting it by the key
        ascii -= key;

        // Check if the decrypted character is outside the range of printable ASCII characters
        if (ascii < 32 || ascii > 126) {
            // Wrap the decrypted character back into the range of printable ASCII characters
            ascii += 95;
        }

        // Convert the decrypted ASCII value back to a character
        decrypted[i] = (char)ascii;
    }

    // Add a null terminator to the end of the decrypted message
    decrypted[strlen(message)] = '\0';

    // Return the decrypted message
    return decrypted;
}

// Function to encrypt a message using the Vigenere cipher
char *encrypt_vigenere(char *message, char *key) {
    // Allocate memory for the encrypted message
    char *encrypted = malloc(strlen(message) + 1);

    // Get the length of the key
    int key_length = strlen(key);

    // Encrypt each character in the message
    for (int i = 0; i < strlen(message); i++) {
        // Get the ASCII value of the character
        int ascii = (int)message[i];

        // Get the ASCII value of the key character
        int key_ascii = (int)key[i % key_length];

        // Encrypt the character by shifting it by the key character
        ascii += key_ascii;

        // Check if the encrypted character is outside the range of printable ASCII characters
        if (ascii < 32 || ascii > 126) {
            // Wrap the encrypted character back into the range of printable ASCII characters
            ascii -= 95;
        }

        // Convert the encrypted ASCII value back to a character
        encrypted[i] = (char)ascii;
    }

    // Add a null terminator to the end of the encrypted message
    encrypted[strlen(message)] = '\0';

    // Return the encrypted message
    return encrypted;
}

// Function to decrypt a message using the Vigenere cipher
char *decrypt_vigenere(char *message, char *key) {
    // Allocate memory for the decrypted message
    char *decrypted = malloc(strlen(message) + 1);

    // Get the length of the key
    int key_length = strlen(key);

    // Decrypt each character in the message
    for (int i = 0; i < strlen(message); i++) {
        // Get the ASCII value of the character
        int ascii = (int)message[i];

        // Get the ASCII value of the key character
        int key_ascii = (int)key[i % key_length];

        // Decrypt the character by shifting it by the key character
        ascii -= key_ascii;

        // Check if the decrypted character is outside the range of printable ASCII characters
        if (ascii < 32 || ascii > 126) {
            // Wrap the decrypted character back into the range of printable ASCII characters
            ascii += 95;
        }

        // Convert the decrypted ASCII value back to a character
        decrypted[i] = (char)ascii;
    }

    // Add a null terminator to the end of the decrypted message
    decrypted[strlen(message)] = '\0';

    // Return the decrypted message
    return decrypted;
}

// Function to print the usage information
void print_usage() {
    printf("Usage: encryption [options] <message>\n");
    printf("Options:\n");
    printf("  -c [key]     Encrypt the message using the Caesar cipher with the specified key\n");
    printf("  -d [key]     Decrypt the message using the Caesar cipher with the specified key\n");
    printf("  -v [key]     Encrypt the message using the Vigenere cipher with the specified key\n");
    printf("  -u [key]     Decrypt the message using the Vigenere cipher with the specified key\n");
    printf("  -h           Print this help message\n");
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided enough arguments
    if (argc < 3) {
        print_usage();
        return 1;
    }

    // Get the message to be encrypted or decrypted
    char *message = argv[argc - 1];

    // Switch on the first argument
    switch (argv[1][1]) {
        case 'c':
            // Check if the user has provided a key
            if (argc < 4) {
                print_usage();
                return 1;
            }

            // Encrypt the message using the Caesar cipher
            printf("Encrypted message: %s\n", encrypt_caesar(message, atoi(argv[2])));
            break;
        case 'd':
            // Check if the user has provided a key
            if (argc < 4) {
                print_usage();
                return 1;
            }

            // Decrypt the message using the Caesar cipher
            printf("Decrypted message: %s\n", decrypt_caesar(message, atoi(argv[2])));
            break;
        case 'v':
            // Check if the user has provided a key
            if (argc < 4) {
                print_usage();
                return 1;
            }

            // Encrypt the message using the Vigenere cipher
            printf("Encrypted message: %s\n", encrypt_vigenere(message, argv[2]));
            break;
        case 'u':
            // Check if the user has provided a key
            if (argc < 4) {
                print_usage();
                return 1;
            }

            // Decrypt the message using the Vigenere cipher
            printf("Decrypted message: %s\n", decrypt_vigenere(message, argv[2]));
            break;
        case 'h':
            // Print the usage information
            print_usage();
            break;
        default:
            // Print an error message
            printf("Invalid option: %s\n", argv[1]);
            print_usage();
            return 1;
    }

    return 0;
}