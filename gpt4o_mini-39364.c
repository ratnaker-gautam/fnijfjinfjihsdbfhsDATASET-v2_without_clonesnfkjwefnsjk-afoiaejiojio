//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to display a peaceful welcome message
void displayWelcome() {
    printf("Welcome to the Peaceful File Encryptor!\n");
    printf("This program will gently encrypt your files with care.\n\n");
}

// Function to handle file encryption
void encryptFile(const char *filePath, int key) {
    FILE *file = fopen(filePath, "rb");
    if (!file) {
        fprintf(stderr, "Could not open the file %s for reading.\n", filePath);
        return;
    }

    // Prepare to write the encrypted data
    char *encryptedFilePath = malloc(strlen(filePath) + 5);
    sprintf(encryptedFilePath, "%s.enc", filePath);
    FILE *encryptedFile = fopen(encryptedFilePath, "wb");
    if (!encryptedFile) {
        fprintf(stderr, "Could not open the file %s for writing.\n", encryptedFilePath);
        fclose(file);
        free(encryptedFilePath);
        return;
    }

    // Read the file and encrypt its content
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        fputc(ch ^ key, encryptedFile); // Simple XOR encryption
    }

    // Close the files
    fclose(file);
    fclose(encryptedFile);
    printf("Your file has been peacefully encrypted as: %s\n\n", encryptedFilePath);
    
    free(encryptedFilePath);
}

// Function to handle file decryption
void decryptFile(const char *filePath, int key) {
    FILE *file = fopen(filePath, "rb");
    if (!file) {
        fprintf(stderr, "Could not open the file %s for reading.\n", filePath);
        return;
    }

    // Prepare to write the decrypted data
    char *decryptedFilePath = malloc(strlen(filePath) - 4); // Remove .enc
    if (decryptedFilePath == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        fclose(file);
        return;
    }

    strncpy(decryptedFilePath, filePath, strlen(filePath) - 4);
    decryptedFilePath[strlen(filePath) - 4] = '\0';
    FILE *decryptedFile = fopen(decryptedFilePath, "wb");
    if (!decryptedFile) {
        fprintf(stderr, "Could not open the file %s for writing.\n", decryptedFilePath);
        fclose(file);
        free(decryptedFilePath);
        return;
    }

    // Read the file and decrypt its content
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        fputc(ch ^ key, decryptedFile); // Simple XOR decryption
    }

    // Close the files
    fclose(file);
    fclose(decryptedFile);
    printf("Your file has been peacefully decrypted as: %s\n\n", decryptedFilePath);
    
    free(decryptedFilePath);
}

// Main function to orchestrate the program flow
int main() {
    displayWelcome();

    char choice;
    const int key = 42; // A fixed key for gentle encryption

    while (1) {
        printf("Would you like to (E)ncrypt a file, (D)ecrypt a file, or (Q)uit? ");
        scanf(" %c", &choice);

        if (choice == 'E' || choice == 'e') {
            char filePath[256];
            printf("Enter the path of the file to encrypt: ");
            scanf("%s", filePath);
            encryptFile(filePath, key);
        } else if (choice == 'D' || choice == 'd') {
            char filePath[256];
            printf("Enter the path of the file to decrypt: ");
            scanf("%s", filePath);
            decryptFile(filePath, key);
        } else if (choice == 'Q' || choice == 'q') {
            printf("Thank you for using the Peaceful File Encryptor! Have a wonderful day!\n");
            break;
        } else {
            printf("Invalid choice. Please choose E, D, or Q.\n\n");
        }
    }
    
    return 0;
}