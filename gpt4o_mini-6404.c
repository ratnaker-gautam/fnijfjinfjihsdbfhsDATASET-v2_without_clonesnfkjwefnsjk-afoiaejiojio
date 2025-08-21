//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to generate a simple QR code-like representation
void generateQRCode(const char *input) {
    int len = strlen(input);
    int size = 21; // Small fixed size for simplicity

    // Create a simple 2D array to represent the QR code
    char qrCode[21][21] = {{' '}};

    // Fill the QR code with patterns based on input length
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if ((i % 2 == 0 && j % 2 == 0) || (i % 2 == 1 && j % 2 == 1)) {
                qrCode[i][j] = '#'; // Black module
            } else {
                qrCode[i][j] = ' '; // White module
            }
            // Add a small variation based on input length
            if (len > 10 && (i + j) % 2 == 0) {
                qrCode[i][j] = ' ';
            } else if (len <= 10 && (i + j) % 2 != 0) {
                qrCode[i][j] = '#';
            }
        }
    }

    // Print the QR code-like pattern
    printf("\nGenerated QR Code-like representation for input: '%s'\n", input);
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            putchar(qrCode[i][j]);
        }
        putchar('\n');
    }
}

// Function to get user input and generate QR code
void getInputAndGenerateQRCode() {
    char input[100];
    printf("Enter the data to encode into QR Code (max 99 chars): ");
    fgets(input, sizeof(input), stdin);
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0'; // Remove newline character
    }
    generateQRCode(input);
}

// Main function
int main() {
    printf("Welcome to the QR Code Generator!\n");
    printf("This program generates a simple representation of a QR Code.\n\n");
    
    // Run the program until the user decides to exit
    while (1) {
        getInputAndGenerateQRCode();
        char choice;
        printf("Do you want to generate another QR code? (y/n): ");
        scanf(" %c", &choice);
        while (getchar() != '\n'); // Clear the input buffer
        if (choice != 'y' && choice != 'Y') {
            printf("Exiting the QR Code Generator. Goodbye!\n");
            break;
        }
    }
    
    return 0;
}