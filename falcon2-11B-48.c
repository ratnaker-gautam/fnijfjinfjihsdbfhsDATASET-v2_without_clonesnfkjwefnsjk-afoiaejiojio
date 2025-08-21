//Falcon2-11B DATASET v1.0 Category: QR code generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void generateQRCode(char *data, int dataLength, char *fileName) {
    FILE *file;
    file = fopen(fileName, "wb");

    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        return;
    }

    int bitmapWidth = 4 * dataLength;
    int bitmapHeight = 4 * dataLength;

    int bitmap[bitmapWidth * bitmapHeight];
    int j = 0;

    for (int i = 0; i < bitmapWidth; i++) {
        for (int k = 0; k < bitmapHeight; k++) {
            int index = (i * bitmapWidth + k);
            int grayValue = 0;
            for (int l = 0; l < dataLength; l++) {
                grayValue += (int)data[l] * pow(2, (dataLength - 1) - l);
            }
            grayValue = floor(grayValue / 4);
            bitmap[index] = (grayValue > 0)? 0 : 1;
        }
    }

    int numRows = bitmapHeight / 8;
    int numCols = bitmapWidth / 8;
    int numBits = numRows * numCols;

    int qrCode[numBits];
    int bit = 0;
    int row = 0;
    int col = 0;
    for (int i = 0; i < numBits; i++) {
        int index = i * 8;
        int grayValue = 0;
        for (int j = 0; j < 8; j++) {
            grayValue += bitmap[index + j];
        }
        if (grayValue > 0) {
            qrCode[bit] = 0;
        } else {
            qrCode[bit] = 1;
        }
        bit++;
        if (bit == 8) {
            bit = 0;
            row++;
            if (row == numRows) {
                row = 0;
                col++;
            }
        }
    }

    int qrCodeLength = bitmapWidth * bitmapHeight * 3 / 2;
    fwrite(&qrCode[0], sizeof(int), qrCodeLength, file);

    fclose(file);
}

int main() {
    char data[] = "Hello, World!";
    int dataLength = strlen(data);

    char fileName[256];
    sprintf(fileName, "qrCode.dat");

    generateQRCode(data, dataLength, fileName);

    printf("QR code generated successfully.\n");

    return 0;
}