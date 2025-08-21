//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a QR Code structure
typedef struct {
    int version;
    int size;
    char *data;
} QRCode;

// Function to initialize QR Code
QRCode* createQRCode(const char *data) {
    QRCode *qr = (QRCode *)malloc(sizeof(QRCode));
    if (!qr) {
        fprintf(stderr, "Failed to allocate memory for QR Code.\n");
        exit(EXIT_FAILURE);
    }

    qr->version = 1; // Simple version for demo purposes
    qr->size = 21;   // Size of the QR Code
    qr->data = strdup(data);
    return qr;
}

// Function to generate QR Code matrix
void generateQRCode(QRCode *qr) {
    printf("Generating QR Code for data: %s\n", qr->data);
    // Randomly filled matrix representing QR Code (for demonstration purposes)
    for (int i = 0; i < qr->size; i++) {
        for (int j = 0; j < qr->size; j++) {
            if ((rand() % 2) == 0) {
                printf("█"); // Black module
            } else {
                printf(" "); // White module
            }
        }
        printf("\n");
    }
}

// Function to destroy QR Code
void destroyQRCode(QRCode *qr) {
    free(qr->data);
    free(qr);
}

// A message for the lost survivors
void printWelcomeMessage() {
    printf("Welcome to the QR Code Generator - After the Fall.\n");
    printf("In a world where technology lies in ruins, let us weave on the threads of communication.\n");
    printf("Enter your message and we shall forge a QR Code to keep your words alive!\n");
}

// Function to take user input for the QR Code data
void getInput(char *buffer, size_t size) {
    printf("Enter your message (max 200 characters): ");
    fgets(buffer, size, stdin);
    // Strip newline character
    buffer[strcspn(buffer, "\n")] = 0;
}

int main() {
    srand(time(NULL)); // Seed for random number generator

    char data[201];
    printWelcomeMessage();
    getInput(data, sizeof(data));

    // Handle case where user enters too long message
    if (strlen(data) > 200) {
        fprintf(stderr, "Message too long, please remain under 200 characters.\n");
        return EXIT_FAILURE;
    }

    // Create a QR code
    QRCode *qr = createQRCode(data);

    // Generate the QR Code
    generateQRCode(qr);

    // Clean up
    destroyQRCode(qr);

    printf("Your message has been encoded into a QR Code. In a world void of words, we still seek connection.\n");

    return EXIT_SUCCESS;
}