//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QR_VERSION 1
#define QR_SIZE 21 // Size for version 1 QR code
#define QR_MODULE_SIZE 3 // Basic module size
#define QR_DATA_SIZE 25 // Arbitrary data size for simplicity

typedef struct {
    unsigned char matrix[QR_SIZE][QR_SIZE];
} QRCode;

void initializeQRCode(QRCode *qr) {
    memset(qr->matrix, 0, sizeof(qr->matrix));
}

void printQRCode(const QRCode *qr) {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            if (qr->matrix[i][j] == 1) {
                printf("██");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void addFinderPatterns(QRCode *qr) {
    int finderPattern[][7] = {
        {1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 1},
        {1, 0, 1, 1, 1, 0, 1},
        {1, 0, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1},
    };
    
    for (int x = 0; x < 7; x++) {
        for (int y = 0; y < 7; y++) {
            qr->matrix[x][y] = finderPattern[x][y];
            qr->matrix[x][QR_SIZE - 1 - y] = finderPattern[x][y];
            qr->matrix[QR_SIZE - 1 - x][y] = finderPattern[x][y];
        }
    }
}

void addAlignmentPattern(QRCode *qr) {
    qr->matrix[6][QR_SIZE - 7] = 1;
    qr->matrix[QR_SIZE - 7][6] = 1;
    qr->matrix[QR_SIZE - 7][QR_SIZE - 7] = 1;
}

void embedData(QRCode *qr, const char *data) {
    int length = strlen(data);
    int index = 0;
    
    for (int i = QR_SIZE - 1; i >= 0; i -= 2) {
        for (int j = QR_SIZE - 1; j >= 0; j--) {
            if (qr->matrix[i][j] == 0 && index < length) {
                qr->matrix[i][j] = (data[index] & 0x01) ? 1 : 0;
                index++;
                if (index < length) {
                    qr->matrix[i][j - 1] = (data[index] & 0x01) ? 1 : 0;
                    index++;
                }
            }
        }
    }
}

void generateQRCode(QRCode *qr, const char *data) {
    initializeQRCode(qr);
    addFinderPatterns(qr);
    addAlignmentPattern(qr);
    embedData(qr, data);
}

int main() {
    QRCode qr;
    char input[QR_DATA_SIZE];

    printf("Enter data to encode in QR Code (max %d chars): ", QR_DATA_SIZE - 1);
    fgets(input, QR_DATA_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    generateQRCode(&qr, input);
    printf("\nGenerated QR Code:\n");
    printQRCode(&qr);
    
    return 0;
}