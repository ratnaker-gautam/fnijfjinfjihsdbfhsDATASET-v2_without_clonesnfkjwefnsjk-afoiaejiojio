//Falcon2-11B DATASET v1.0 Category: QR code reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

// Function to decode QR code
bool decodeQRCode(char* qr_code) {
    // Check if QR code is valid
    if (strlen(qr_code)!= 7 || qr_code[0]!= 'Q' || qr_code[1]!= 'R' || qr_code[2]!= 'C') {
        return false;
    }

    // Convert QR code to binary
    int binary[4];
    for (int i = 0; i < 4; i++) {
        binary[i] = (qr_code[3 * i + 1] - '0') * pow(2, 3 * i + 2) + (qr_code[3 * i + 2] - '0');
    }

    // Calculate checksum
    int checksum = 0;
    for (int i = 0; i < 4; i++) {
        checksum += binary[i];
    }
    checksum = (checksum % 16) + 1;

    // Check if checksum matches
    if (binary[4]!= checksum) {
        return false;
    }

    // Convert binary to decimal
    long decimal = 0;
    for (int i = 0; i < 4; i++) {
        decimal += binary[i] * pow(2, 4 - i - 1);
    }

    // Convert decimal to text
    char* result = (char*) malloc(sizeof(char) * 40);
    sprintf(result, "%ld", decimal);

    // Print result
    printf("Decoded text: %s\n", result);

    free(result);

    return true;
}

int main() {
    char qr_code[] = "QRCODEHERE";

    if (decodeQRCode(qr_code)) {
        printf("QR code decoded successfully!\n");
    } else {
        printf("QR code decoding failed.\n");
    }

    return 0;
}