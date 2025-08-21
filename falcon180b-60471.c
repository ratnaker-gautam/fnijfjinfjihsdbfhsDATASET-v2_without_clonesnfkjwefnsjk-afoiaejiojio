//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a QR code
void generate_qr_code(char* input, int size) {
    // Initialize the QR code matrix
    int matrix[size][size];
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = 0;
        }
    }

    // Convert the input string to binary
    char binary[strlen(input)];
    for (int i = 0; i < strlen(input); i++) {
        sprintf(&binary[i], "%d", input[i]);
    }

    // Fill the QR code matrix with the binary data
    int count = 0;
    int row = 0;
    int col = 0;
    for (int i = 0; i < strlen(binary); i++) {
        if (binary[i] == '1') {
            matrix[row][col] = 1;
        }
        count++;
        if (count == size) {
            row++;
            col = 0;
            count = 0;
        } else if (count == size * 2) {
            break;
        } else {
            col++;
        }
    }

    // Add the QR code border and formatting
    for (int i = 0; i < size; i++) {
        matrix[i][0] = 1;
        matrix[i][size - 1] = 1;
    }
    for (int j = 0; j < size; j++) {
        matrix[0][j] = 1;
        matrix[size - 1][j] = 1;
    }

    // Print the QR code matrix
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (matrix[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Prompt the user for input
    char input[100];
    printf("Enter the text to be encoded as a QR code: ");
    scanf("%s", input);

    // Prompt the user for QR code size
    int size;
    printf("Enter the size of the QR code (between 1 and 100): ");
    scanf("%d", &size);

    // Generate the QR code
    generate_qr_code(input, size);

    return 0;
}