//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate QR code
void generate_qr_code(int size, char *data) {
    // Initialize QR code matrix
    int matrix[size][size];
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = 0;
        }
    }

    // Set position and size of QR code modules
    int pos = (size - 1) / 2;
    int module_size = size / 4;

    // Fill QR code matrix with modules
    int x, y;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i >= pos - module_size && i < pos + module_size && j >= pos - module_size && j < pos + module_size) {
                matrix[i][j] = 1;
            }
        }
    }

    // Add data to QR code matrix
    int data_size = strlen(data);
    int data_pos = 0;
    while (data_pos < data_size) {
        int bit = data[data_pos] - '0';
        for (int i = 0; i < 8; i++) {
            int row = pos - 8 + i;
            int col = pos - 8 + i;
            if (bit & 1) {
                matrix[row][col] = 1;
            }
            bit >>= 1;
        }
        data_pos++;
    }

    // Print QR code matrix
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (matrix[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Get user input for QR code size and data
    int size;
    printf("Enter QR code size (between 1 and 40): ");
    scanf("%d", &size);

    char data[100];
    printf("Enter data to encode in QR code: ");
    scanf("%s", data);

    // Generate QR code
    srand(time(NULL));
    generate_qr_code(size, data);

    return 0;
}