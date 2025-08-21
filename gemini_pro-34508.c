//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define QR_VERSION 4
#define QR_SIZE (4 * QR_VERSION + 17)

// Function prototypes
void init_qrcode(unsigned char *qrcode);
void set_qrcode_version(unsigned char *qrcode, int version);
void set_qrcode_error_correction(unsigned char *qrcode, int level);
void set_qrcode_data(unsigned char *qrcode, const unsigned char *data, int length);
void generate_qrcode(unsigned char *qrcode);
void print_qrcode(const unsigned char *qrcode);

// Main function
int main(void) {
    // Allocate memory for the QR code
    unsigned char *qrcode = malloc(QR_SIZE * QR_SIZE);
    if (!qrcode) {
        fprintf(stderr, "Error: Could not allocate memory for QR code\n");
        return 1;
    }

    // Initialize the QR code
    init_qrcode(qrcode);

    // Set the QR code version
    set_qrcode_version(qrcode, QR_VERSION);

    // Set the QR code error correction level
    set_qrcode_error_correction(qrcode, 1); // Level L

    // Set the QR code data
    const unsigned char data[] = "Hello, world!";
    set_qrcode_data(qrcode, data, strlen(data));

    // Generate the QR code
    generate_qrcode(qrcode);

    // Print the QR code
    print_qrcode(qrcode);

    // Free the memory allocated for the QR code
    free(qrcode);

    return 0;
}

// Initialize the QR code
void init_qrcode(unsigned char *qrcode) {
    memset(qrcode, 0, QR_SIZE * QR_SIZE);
}

// Set the QR code version
void set_qrcode_version(unsigned char *qrcode, int version) {
    qrcode[0] = 0x01; // Version marker
    qrcode[1] = version;
}

// Set the QR code error correction level
void set_qrcode_error_correction(unsigned char *qrcode, int level) {
    qrcode[2] = 0x00; // Error correction level marker
    qrcode[3] = level;
}

// Set the QR code data
void set_qrcode_data(unsigned char *qrcode, const unsigned char *data, int length) {
    int i, j;
    for (i = 0; i < length; i++) {
        for (j = 0; j < 8; j++) {
            qrcode[i * 8 + j + 8] = (data[i] >> j) & 1;
        }
    }
}

// Generate the QR code
void generate_qrcode(unsigned char *qrcode) {
    int i, j;
    for (i = 0; i < QR_SIZE; i++) {
        for (j = 0; j < QR_SIZE; j++) {
            if (i == 0 || i == QR_SIZE - 1 || j == 0 || j == QR_SIZE - 1) {
                qrcode[i * QR_SIZE + j] = 0x01; // Border
            } else {
                qrcode[i * QR_SIZE + j] = (i + j) % 2; // Checkerboard pattern
            }
        }
    }
}

// Print the QR code
void print_qrcode(const unsigned char *qrcode) {
    int i, j;
    for (i = 0; i < QR_SIZE; i++) {
        for (j = 0; j < QR_SIZE; j++) {
            printf(qrcode[i * QR_SIZE + j] ? "██" : "  ");
        }
        printf("\n");
    }
}