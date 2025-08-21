//Code Llama-13B DATASET v1.0 Category: QR code reader ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

// Structure to store information about a QR code
typedef struct {
    char code[MAX_STR_LEN];
    char data[MAX_STR_LEN];
} QRCode;

// Function to read a QR code
QRCode read_qr_code() {
    QRCode qr;
    char line[MAX_STR_LEN];
    while (fgets(line, MAX_STR_LEN, stdin)) {
        // Check if the line starts with "QR:"
        if (strncmp(line, "QR:", 3) == 0) {
            // Extract the QR code and data
            char* code = line + 3;
            char* data = strchr(line, ':') + 1;
            // Copy the QR code and data to the structure
            strcpy(qr.code, code);
            strcpy(qr.data, data);
            // Break out of the loop
            break;
        }
    }
    return qr;
}

// Function to print a QR code
void print_qr_code(QRCode qr) {
    printf("QR Code: %s\n", qr.code);
    printf("Data: %s\n", qr.data);
}

// Function to check if a QR code is valid
int is_valid_qr_code(QRCode qr) {
    // Check if the QR code is not empty
    if (strlen(qr.code) == 0) {
        return 0;
    }
    // Check if the data is not empty
    if (strlen(qr.data) == 0) {
        return 0;
    }
    // Check if the QR code and data are not the same
    if (strcmp(qr.code, qr.data) == 0) {
        return 0;
    }
    // Check if the QR code and data are not too long
    if (strlen(qr.code) > MAX_STR_LEN || strlen(qr.data) > MAX_STR_LEN) {
        return 0;
    }
    // Check if the QR code contains invalid characters
    for (int i = 0; i < strlen(qr.code); i++) {
        if (!isalnum(qr.code[i])) {
            return 0;
        }
    }
    // Check if the data contains invalid characters
    for (int i = 0; i < strlen(qr.data); i++) {
        if (!isalnum(qr.data[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    // Read a QR code
    QRCode qr = read_qr_code();
    // Check if the QR code is valid
    if (is_valid_qr_code(qr)) {
        // Print the QR code and data
        print_qr_code(qr);
    } else {
        printf("Invalid QR code\n");
    }
    return 0;
}