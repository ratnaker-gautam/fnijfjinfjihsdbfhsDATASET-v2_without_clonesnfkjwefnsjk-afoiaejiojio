//Falcon2-11B DATASET v1.0 Category: QR code generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Define QR code data
    char data[] = "Hello, World!";
    int dataLen = strlen(data);

    // Define QR code parameters
    int width = 100;
    int height = 100;

    // Initialize QR code matrix
    int matrix[height][width];

    // Set QR code matrix values
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (i + j < dataLen) {
                matrix[i][j] = data[i + j] - '0';
            } else {
                matrix[i][j] = 0;
            }
        }
    }

    // Generate QR code
    int blackCount = 0;
    int whiteCount = 0;
    int currentX = 0;
    int currentY = 0;
    int currentValue = 0;
    int currentColor = 0;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            currentValue = matrix[i][j];
            currentColor = (currentValue > 0)? 1 : 0;
            blackCount += currentColor;
            whiteCount += (width - blackCount);

            if (currentX + currentColor == 0) {
                currentX = 0;
                currentY += currentColor;
            } else if (currentX + currentColor == width) {
                currentX = width - currentColor;
                currentY += (width - currentColor);
            } else {
                currentX += currentColor;
            }
        }
    }

    // Print QR code
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (matrix[i][j] == 0) {
                printf(" ");
            } else {
                printf("%d", matrix[i][j]);
            }
        }
        printf("\n");
    }

    // Print QR code statistics
    printf("Black pixels: %d\n", blackCount);
    printf("White pixels: %d\n", whiteCount);

    return 0;
}