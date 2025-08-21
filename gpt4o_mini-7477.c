//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SIZE 21 // The size of the QR code grid
#define VERSION 1

char qr_code[SIZE][SIZE];

// Function to implement the surreal dream of filling with black and white squares
void fill_squares() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                qr_code[i][j] = '#'; // Fill with block symbols for black squares
            } else {
                qr_code[i][j] = ' '; // Empty spaces for white squares
            }
        }
    }
}

// Function to add a mystical border around the QR code
void add_border() {
    for (int i = 0; i < SIZE; i++) {
        qr_code[i][0] = '*'; // Left border
        qr_code[i][SIZE - 1] = '*'; // Right border
    }
    for (int j = 0; j < SIZE; j++) {
        qr_code[0][j] = '*'; // Top border
        qr_code[SIZE - 1][j] = '*'; // Bottom border
    }
}

// Function to store surreal data into QR format (just a random string for dreaming)
void dream_data(const char *data) {
    int len = strlen(data);
    for (int i = 1; i < SIZE - 1 && i < len + 1; i++) {
        qr_code[i][1] = data[i - 1]; // Place characters of data into the QR code
    }
}

// Function to surpass reality by printing the QR code as a surrealistic painting
void print_qr_code() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", qr_code[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize QR code with spaces
    memset(qr_code, ' ', sizeof(qr_code));

    // The surreal string of life that we are encoding into our artistic QR
    const char *dream_string = "Expanses of infinity";

    // Fill squares of the QR dreamland
    fill_squares();
    
    // Surrealistic borders that define our artistic vision
    add_border();

    // Insert the dream data into the QR code
    dream_data(dream_string);

    // Reveal the quantum art that is our QR code
    print_qr_code();

    return 0;
}