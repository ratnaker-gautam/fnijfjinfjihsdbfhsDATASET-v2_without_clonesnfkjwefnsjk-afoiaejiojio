//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Behold! A simple QR Code creation in the ancient land of C
// Where knights and fair maidens might meet their fateful destinies.
// Let us begin our jousting with the creation of QR codes.

#define QR_SIZE 21 // A noble size for our QR code
#define BLACK '■' // The mighty black block
#define WHITE ' ' // The gentle white space

// Function to create a noble QR code
void create_noble_qr_code(char qr_code[QR_SIZE][QR_SIZE], const char *text) {
    // Set the borders of the QR code
    for (int r = 0; r < QR_SIZE; r++) {
        for (int c = 0; c < QR_SIZE; c++) {
            if (r == 0 || r == QR_SIZE - 1 || c == 0 || c == QR_SIZE - 1) {
                qr_code[r][c] = BLACK;
            } else {
                qr_code[r][c] = WHITE;
            }
        }
    }

    // Encode text in a simple manner
    int index = 0;
    for (int r = 1; r < QR_SIZE - 1; r++) {
        for (int c = 1; c < QR_SIZE - 1; c++) {
            if (index < strlen(text)) {
                qr_code[r][c] = (text[index] % 2 == 0) ? BLACK : WHITE; // Even: BLACK, Odd: WHITE
                index++;
            } else {
                break;
            }
        }
        if (index >= strlen(text)) {
            break;
        }
    }
}

// Function to display the QR code upon the screen
void display_qr_code(char qr_code[QR_SIZE][QR_SIZE]) {
    for (int r = 0; r < QR_SIZE; r++) {
        for (int c = 0; c < QR_SIZE; c++) {
            printf("%c", qr_code[r][c]);
        }
        printf("\n");
    }
}

// The grand tale of the main function
int main() {
    char qr_code[QR_SIZE][QR_SIZE]; // Array to hold our QR Code
    char text[50]; // Noble text containing the message

    // The mighty scribe inquiring of the text 
    printf("Enter the text to be marked upon the QR code (max 49 characters): ");
    fgets(text, sizeof(text), stdin);
    
    // Remove the line ending
    text[strcspn(text, "\n")] = 0;

    // Create the noble QR code
    create_noble_qr_code(qr_code, text);

    // Show the glorious QR code
    printf("\nBehold the QR code of your text:\n");
    display_qr_code(qr_code);

    return 0;
}