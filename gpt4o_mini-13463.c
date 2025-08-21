//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qrencode.h>

void generate_qr_code(const char *text) {
    QRcode *qrcode;
    
    // Generate QR Code
    qrcode = QRcode_encodeString(text, 0, QR_ECLEVEL_L, QR_MODE_8, 1);
    if (qrcode == NULL) {
        fprintf(stderr, "Error! Unable to generate QR Code for the text.\n");
        return;
    }

    // Print the QR Code to the console
    for (int y = 0; y < qrcode->width; y++) {
        for (int x = 0; x < qrcode->width; x++) {
            if (qrcode->data[y * qrcode->width + x] & 1) {
                putchar('█'); // Black square
            } else {
                putchar(' '); // White space
            }
        }
        putchar('\n');
    }

    QRcode_free(qrcode);
}

int main() {
    char input[256];

    printf("Welcome to the QR Code Generator!\n");
    printf("Oh my, what do you want to encode today? Please input your text: ");
    
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
    } else {
        fprintf(stderr, "Oops! Failed to read input.\n");
        exit(1);
    }

    // Shocked at user's input length
    if (strlen(input) == 0) {
        fprintf(stderr, "OMG! You entered nothing! Goodbye.\n");
        exit(1);
    }

    printf("Generating QR Code for: \"%s\"\n", input);
    generate_qr_code(input);
    
    printf("The QR Code has been generated! Scan it with your smartphone!\n");
    return 0;
}