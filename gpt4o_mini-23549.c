//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <qrencode.h>

#define SHAPE_SIZE 10

// Function to generate QR code and display it in shape
void generate_qr_code(const char* text, int shape_type) {
    QRcode* qrcode = QRcode_encodeString(text, 0, QR_ECLEVEL_L, QR_MODE_8, 1);
    if (qrcode == NULL) {
        fprintf(stderr, "Failed to generate QR Code.\n");
        return;
    }

    // Display the QR code in different shapes
    for (int y = 0; y < qrcode->width; y++) {
        for (int x = 0; x < qrcode->width; x++) {
            int is_module = (qrcode->data[y * qrcode->width + x] & 0x01);
            char ch = is_module ? '█' : ' ';

            // Change output based on shape_type
            switch (shape_type) {
                case 1: // Square shape
                    printf("%c%c", ch, ch);
                    break;

                case 2: // Circle shape costume
                    printf("%c ", ch);
                    break;

                case 3: // Triangle/cornered shape
                    if (is_module) {
                        printf("▲");
                    } else {
                        printf(" ");
                    }
                    break;

                default: // Default square
                    printf("%c ", ch);
                    break;
            }
        }
        printf("\n");
    }

    QRcode_free(qrcode);
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <text> <shape_type>\n", argv[0]);
        fprintf(stderr, "shape_type:\n");
        fprintf(stderr, "1 - Square shape\n");
        fprintf(stderr, "2 - Circular shape\n");
        fprintf(stderr, "3 - Triangular shape\n");
        return EXIT_FAILURE;
    }
    
    const char* text = argv[1];
    int shape_type = atoi(argv[2]);

    // Validate shape type
    if (shape_type < 1 || shape_type > 3) {
        fprintf(stderr, "Invalid shape type. Please use 1, 2, or 3.\n");
        return EXIT_FAILURE;
    }

    // Generate the QR code in specified shape
    printf("Generating QR Code for: '%s' with shape type %d\n", text, shape_type);
    generate_qr_code(text, shape_type);

    return EXIT_SUCCESS;
}