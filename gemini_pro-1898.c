//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to generate QR code from a string
void generateQR(char *str) {
    // Convert string to binary representation
    int len = strlen(str);
    char *binStr = (char *)malloc(len * 8 + 1);
    for (int i = 0; i < len; i++) {
        for (int j = 7; j >= 0; j--) {
            binStr[i * 8 + 7 - j] = (str[i] >> j) & 1 ? '1' : '0';
        }
    }
    binStr[len * 8] = '\0';

    // Initialize QR code matrix
    int size = len * 8 + 17;
    char **qrMatrix = (char **)malloc(size * sizeof(char *));
    for (int i = 0; i < size; i++) {
        qrMatrix[i] = (char *)malloc(size * sizeof(char));
        for (int j = 0; j < size; j++) {
            qrMatrix[i][j] = ' ';
        }
    }

    // Add finder patterns
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            qrMatrix[i][j] = qrMatrix[i][size - 1 - j] = qrMatrix[size - 1 - i][j] = qrMatrix[size - 1 - i][size - 1 - j] = '█';
        }
    }

    // Add timing patterns
    for (int i = 7; i < 14; i++) {
        qrMatrix[i][6] = qrMatrix[size - 1 - i][6] = '█';
        qrMatrix[6][i] = qrMatrix[6][size - 1 - i] = '█';
    }

    // Add alignment patterns
    int alignSize = (size - 21) / 4;
    for (int i = 6 + alignSize; i < size - 6 - alignSize; i += alignSize) {
        for (int j = 6 + alignSize; j < size - 6 - alignSize; j += alignSize) {
            qrMatrix[i][j] = qrMatrix[i][size - 1 - j] = qrMatrix[size - 1 - i][j] = qrMatrix[size - 1 - i][size - 1 - j] = '█';
        }
    }

    // Add version information
    char *versionStr = "00001000"; // Version 1
    for (int i = 0; i < 8; i++) {
        qrMatrix[6][i] = qrMatrix[size - 1 - 6][i] = versionStr[i] == '0' ? ' ' : '█';
        qrMatrix[i][6] = qrMatrix[i][size - 1 - 6] = versionStr[i] == '0' ? ' ' : '█';
    }

    // Add data bits
    int x = 9, y = size - 1;
    int direction = 1;
    for (int i = 0; i < len * 8; i++) {
        qrMatrix[x][y] = binStr[i] == '0' ? ' ' : '█';
        if (direction == 1) {
            if (y == size - 1) {
                direction = -1;
                y = size - 1 - 8;
            } else {
                y++;
                if (qrMatrix[x][y] != ' ') {
                    y++;
                    x++;
                }
            }
        } else {
            if (x == 8) {
                direction = 1;
                y = size - 1;
            } else {
                x--;
                if (qrMatrix[x][y] != ' ') {
                    x--;
                    y++;
                }
            }
        }
    }

    // Add mask patterns
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if ((i + j) % 2 == 0) {
                qrMatrix[i][j] = qrMatrix[i][j] == ' ' ? '■' : ' ';
            } else {
                qrMatrix[i][j] = qrMatrix[i][j] == ' ' ? '□' : ' ';
            }
        }
    }

    // Print QR code
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%c", qrMatrix[i][j]);
        }
        printf("\n");
    }

    // Free allocated memory
    for (int i = 0; i < size; i++) {
        free(qrMatrix[i]);
    }
    free(qrMatrix);
    free(binStr);
}

int main() {
    char *str = "Hello, world!";
    generateQR(str);
    return 0;
}