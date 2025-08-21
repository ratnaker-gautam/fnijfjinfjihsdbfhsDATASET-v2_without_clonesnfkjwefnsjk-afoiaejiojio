//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to generate QR code
void generateQRCode(char *input, int size) {
    // Initialize QR code matrix
    int matrix[size][size];
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = 0;
        }
    }

    // Convert input string to binary format
    char binary[strlen(input)];
    for (int i = 0; i < strlen(input); i++) {
        sprintf(&binary[i], "%d", input[i]);
    }

    // Fill QR code matrix with binary values
    int x = 0, y = 0;
    for (int i = 0; i < strlen(binary); i++) {
        if (binary[i] == '1') {
            matrix[y][x] = 1;
        }
        x++;
        if (x == size) {
            x = 0;
            y++;
        }
    }

    // Print QR code matrix
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char input[100];
    printf("Enter input string: ");
    scanf("%s", input);

    // Get QR code size from user
    int size;
    printf("Enter QR code size: ");
    scanf("%d", &size);

    // Generate QR code
    generateQRCode(input, size);

    return 0;
}