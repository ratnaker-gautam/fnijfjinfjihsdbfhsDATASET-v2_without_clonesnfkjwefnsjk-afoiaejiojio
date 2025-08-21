//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QR_SIZE 21 // Size for a small QR code (version 1)
#define BLACK '█'
#define WHITE ' '

char qr_code[QR_SIZE][QR_SIZE];

// Function to initialize the QR code array with white spaces
void initialize_qr_code() {
    for (int i = 0; i < QR_SIZE; i++)
        for (int j = 0; j < QR_SIZE; j++)
            qr_code[i][j] = WHITE;
}

// Recursive function to fill the QR code
void fill_qr_code(int x, int y, int size) {
    if (size <= 0) return;

    // Using recursion to create patterns in the QR code
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i < size / 2 && j < size / 2) {
                qr_code[x + i][y + j] = BLACK;
            } else if (i < size / 2 && j >= size / 2) {
                qr_code[x + i][y + j] = WHITE;
            } else if (i >= size / 2 && j < size / 2) {
                qr_code[x + i][y + j] = WHITE;
            } else {
                qr_code[x + i][y + j] = BLACK;
            }
        }
    }
    fill_qr_code(x + size / 2, y, size / 2);
    fill_qr_code(x, y + size / 2, size / 2);
    fill_qr_code(x + size / 2, y + size / 2, size / 2);
}

// Function to print the QR code
void print_qr_code() {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            printf("%c", qr_code[i][j]);
        }
        printf("\n");
    }
}

// Main function to generate and display the QR code
int main() {
    initialize_qr_code();
    fill_qr_code(0, 0, QR_SIZE);
    
    printf("Generated QR Code:\n");
    print_qr_code();
    
    return 0;
}