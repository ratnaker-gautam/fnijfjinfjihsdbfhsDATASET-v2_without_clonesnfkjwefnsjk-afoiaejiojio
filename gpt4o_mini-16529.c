//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#define QR_VERSION        1
#define QR_SIZE           21    // Size for a version 1 QR Code
#define MAX_DATA_SIZE     255   // Maximum data length for QR Code
#define BLACK             0
#define WHITE             255

typedef struct {
    uint8_t version;
    uint8_t size;
    uint8_t data[MAX_DATA_SIZE];
    uint8_t dataLength;
} QRCode;

// Function declarations
void generateQRCode(QRCode *qr);
void printQRCode(const QRCode *qr);
void encodeData(const char *input, QRCode *qr);
void fillAlignmentPatterns(QRCode *qr);
void addTimingPatterns(QRCode *qr);
void addDataToMatrix(QRCode *qr);
bool validateInputSize(const char *input);
void createQuietZone(uint8_t matrix[QR_SIZE + 8][QR_SIZE + 8]);
void addVersionInfo(uint8_t matrix[QR_SIZE + 8][QR_SIZE + 8]);

// QR Code matrix to hold generated QR code
uint8_t qrMatrix[QR_SIZE + 8][QR_SIZE + 8];

int main() {
    char inputData[MAX_DATA_SIZE];
    printf("Enter the data (max %d characters) to encode in QR Code: ", MAX_DATA_SIZE);
    
    if (fgets(inputData, sizeof(inputData), stdin) == NULL) {
        fprintf(stderr, "Input error. Exiting!\n");
        exit(EXIT_FAILURE);
    }
    inputData[strcspn(inputData, "\n")] = '\0'; // Remove newline

    if (!validateInputSize(inputData)) {
        fprintf(stderr, "Input is too long! Must be less than %d characters. Exiting!\n", MAX_DATA_SIZE);
        exit(EXIT_FAILURE);
    }

    QRCode qr;
    memset(&qr, 0, sizeof(QRCode));
    qr.version = QR_VERSION;
    
    encodeData(inputData, &qr);
    generateQRCode(&qr);
    printQRCode(&qr);

    return 0;
}

void generateQRCode(QRCode *qr) {
    memset(qrMatrix, WHITE, sizeof(qrMatrix));

    createQuietZone(qrMatrix);
    fillAlignmentPatterns(qr);
    addTimingPatterns(qr);
    addDataToMatrix(qr);
    addVersionInfo(qrMatrix);
}

void printQRCode(const QRCode *qr) {
    printf("Generated QR Code:\n");
    for (int i = 0; i < qr->size + 8; i++) {
        for (int j = 0; j < qr->size + 8; j++) {
            if (qrMatrix[i][j] == BLACK) {
                printf("██");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void encodeData(const char *input, QRCode *qr) {
    strncpy((char *)qr->data, input, MAX_DATA_SIZE);
    qr->dataLength = strlen(input);
    qr->size = QR_SIZE; // For now, fixed size based on version
}

void fillAlignmentPatterns(QRCode *qr) {
    // For version 1, fixed positioning
    qrMatrix[18][18] = BLACK; // Example fixed alignment position
    qrMatrix[18][17] = BLACK;
    qrMatrix[17][18] = BLACK;
}

void addTimingPatterns(QRCode *qr) {
    for (int i = 8; i < qr->size + 8; i++) {
        qrMatrix[i][6] = (i % 2 == 0) ? BLACK : WHITE; // Vertical timing
        qrMatrix[6][i] = (i % 2 == 0) ? BLACK : WHITE; // Horizontal timing
    }
}

void addDataToMatrix(QRCode *qr) {
    // Simplified example of populating the data
    for (int i = 0; i < qr->dataLength; i++) {
        for (int j = 0; j < 8; j++) {
            if (qr->data[i] & (1 << (7 - j))) {
                qrMatrix[i + 1][j + 1] = BLACK; // Place data as black pixel
            }
        }
    }
}

bool validateInputSize(const char *input) {
    return strlen(input) < MAX_DATA_SIZE;
}

void createQuietZone(uint8_t matrix[QR_SIZE + 8][QR_SIZE + 8]) {
    for (int i = 0; i < QR_SIZE + 8; i++) {
        for (int j = 0; j < QR_SIZE + 8; j++) {
            if (i < 4 || i >= (QR_SIZE + 8) - 4 || j < 4 || j >= (QR_SIZE + 8) - 4) {
                matrix[i][j] = WHITE;
            }
        }
    }
}

void addVersionInfo(uint8_t matrix[QR_SIZE + 8][QR_SIZE + 8]) {
    // Sample version info for QR version 1
    uint8_t versionInfo[6] = {0, 1, 0, 1, 1, 0}; // Example binary for demonstration
    for (int i = 0; i < 6; i++) {
        matrix[0][QR_SIZE + i] = versionInfo[i] ? BLACK : WHITE;
    }
}