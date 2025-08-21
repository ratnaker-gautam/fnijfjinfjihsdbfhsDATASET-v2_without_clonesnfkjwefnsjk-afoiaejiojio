//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16

// Function to generate a random key 
void generateKey(unsigned char *key) {
    srand(time(0));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256; // Random byte (0-255)
    }
}

// XOR encryption function
void xorEncryptDecrypt(unsigned char *input, unsigned char *output, unsigned char *key, int length) {
    for (int i = 0; i < length; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE]; // XOR each byte with key
    }
}

// Function to print bytes in hexadecimal format
void printHex(const unsigned char *data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

// Function to display the menu options
void displayMenu() {
    printf("=== Simple XOR Encryption Program ===\n");
    printf("1: Encrypt\n");
    printf("2: Decrypt\n");
    printf("3: Generate New Key\n");
    printf("4: Exit\n");
    printf("=====================================\n");
}

// Main function
int main() {
    unsigned char key[KEY_SIZE];
    unsigned char data[1024]; // Buffer for data
    unsigned char output[1024]; // Buffer for output
    int choice, length;

    // Generate an initial random key
    generateKey(key);
    printf("Initial Key: ");
    printHex(key, KEY_SIZE);

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Encrypt
                printf("Enter the length of data to encrypt (up to 1024): ");
                scanf("%d", &length);
                if (length > 1024) {
                    printf("Invalid length! Please enter a value up to 1024.\n");
                    break;
                }

                printf("Enter your data: ");
                scanf(" %[^\n]", data);
                
                // Make sure length doesn't exceed actual data length
                if (length > strlen(data)) {
                    printf("Warning: Adjusted length to actual input length: %lu\n", strlen(data));
                    length = strlen(data);
                }

                xorEncryptDecrypt(data, output, key, length);
                printf("Encrypted Data (Hex): ");
                printHex(output, length);
                break;

            case 2: // Decrypt
                printf("Enter the length of data to decrypt (up to 1024): ");
                scanf("%d", &length);
                if (length > 1024) {
                    printf("Invalid length! Please enter a value up to 1024.\n");
                    break;
                }

                printf("Enter your encrypted data (in hex): ");
                for (int i = 0; i < length; i++) {
                    scanf("%2hhx", &output[i]); // Read hex input
                }
                
                xorEncryptDecrypt(output, data, key, length);
                data[length] = '\0'; // Null-terminate to convert to string
                printf("Decrypted Data: %s\n", data);
                break;

            case 3: // Generate New Key
                generateKey(key);
                printf("New Key Generated: ");
                printHex(key, KEY_SIZE);
                break;

            case 4: // Exit
                printf("Exiting program. Goodbye!\n");
                return 0;

            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}