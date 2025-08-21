//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <qrencode.h>
#include <time.h>
#include <string.h>

#define QRCODE_SIZE 256

void generate_random_filename(char *filename, size_t length) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    
    for (size_t i = 0; i < length - 1; i++) {
        int key = rand() % (int)(sizeof(charset) - 1);
        filename[i] = charset[key];
    }
    filename[length - 1] = '\0'; // Null-terminate string
}

void create_qr_code(const char *text, const char *filename) {
    QRcode *qrcode = QRcode_encodeString(text, 0, QR_ECLEVEL_L, QR_MODE_8, 1);

    if (qrcode == NULL) {
        fprintf(stderr, "QR Code generation failed!\n");
        exit(EXIT_FAILURE);
    }

    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Could not open file for writing: %s\n", filename);
        QRcode_free(qrcode);
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "P6\n%d %d\n255\n", qrcode->width, qrcode->width);
    for (int y = 0; y < qrcode->width; y++) {
        for (int x = 0; x < qrcode->width; x++) {
            unsigned char color = (qrcode->data[y * qrcode->width + x] & 1) ? 0 : 255;
            fputc(color, fp);
            fputc(color, fp);
            fputc(color, fp);
        }
    }

    fclose(fp);
    QRcode_free(qrcode);
}

int main() {
    char input_text[QRCODE_SIZE];
    char filename[20];

    printf("🔍 Welcome to the Surprising QR Code Generator! 🎉\n");
    
    printf("Please enter the text you want to encode in your QR code (max %d characters):\n", QRCODE_SIZE - 1);
    if (fgets(input_text, sizeof(input_text), stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return EXIT_FAILURE;
    }
    
    // Remove newline character from fgets
    size_t len = strlen(input_text);
    if (len > 0 && input_text[len - 1] == '\n') {
        input_text[len - 1] = '\0';
    }

    // Generate a random filename for the QR code
    srand(time(NULL)); // Seed the random number generator
    generate_random_filename(filename, sizeof(filename));
    strcat(filename, ".png"); // Append the ".png" extension

    printf("🚀 Generating your QR Code... Please wait!\n");
    create_qr_code(input_text, filename);
    
    printf("✅ Your QR Code has been created and saved as: %s\n", filename);
    printf("🎯 Scan it with a QR code reader to reveal your surprise!\n");

    return EXIT_SUCCESS;
}