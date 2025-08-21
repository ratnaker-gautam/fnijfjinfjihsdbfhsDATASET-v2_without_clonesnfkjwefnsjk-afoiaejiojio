//Falcon2-11B DATASET v1.0 Category: QR code generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define QR_SIZE 512

/* Generate QR code based on given data */
void generateQRCode(const char* data, char* qrCode) {
    // Convert data to binary format
    uint8_t dataBin[QR_SIZE];
    for (int i = 0; i < strlen(data); i++) {
        dataBin[i] = (uint8_t) data[i];
    }

    // Create QR code image
    int width, height;
    width = QR_SIZE / 3;
    height = QR_SIZE / 2;
    uint8_t pixels[width * height];
    int x, y, color;

    // Fill pixels array with QR code image
    for (int i = 0; i < width * height; i++) {
        pixels[i] = 0;
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            x = i * width + j;
            color = 0;
            for (int k = 0; k < 4; k++) {
                int mask = (1 << (3 - k)) & dataBin[i * width * 4 + j * 4 + k];
                if (mask) {
                    color |= (1 << (7 - k));
                }
            }
            pixels[x] = color;
        }
    }

    // Write pixels to qrCode array
    for (int i = 0; i < width * height; i++) {
        qrCode[i] = pixels[i];
    }
}

int main() {
    char qrCode[QR_SIZE];
    const char* data = "Hello, World!";

    generateQRCode(data, qrCode);

    printf("QR code: %s\n", qrCode);

    return 0;
}