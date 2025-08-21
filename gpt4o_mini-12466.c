//GPT-4o-mini DATASET v1.0 Category: Image Steganography ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(1)

typedef struct {
    unsigned short bfType;
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;
} BITMAPFILEHEADER;

typedef struct {
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
} BITMAPINFOHEADER;

void hide_message_into_image(const char *image_path, const char *message) {
    FILE *image = fopen(image_path, "rb+");
    if (!image) {
        perror("Failed to open image");
        exit(1);
    }

    BITMAPFILEHEADER bfh;
    fread(&bfh, sizeof(BITMAPFILEHEADER), 1, image);
    BITMAPINFOHEADER bih;
    fread(&bih, sizeof(BITMAPINFOHEADER), 1, image);

    if (bih.biBitCount != 24) {
        fprintf(stderr, "Only 24-bit BMP files are supported!\n");
        fclose(image);
        return;
    }

    fseek(image, bfh.bfOffBits, SEEK_SET);

    // Calculate the message size
    int message_length = strlen(message);
    char message_with_terminator[message_length + 1];
    strcpy(message_with_terminator, message);
    strcat(message_with_terminator, "\0");

    // Surprise!!! Now to hide it
    for (int i = 0; i < message_length; i++) {
        unsigned char pixel[3];
        fread(pixel, sizeof(unsigned char), 3, image); // Read pixel

        // Modify the least significant bit of the blue channel to hide the message
        pixel[0] = (pixel[0] & ~1) | ((message_with_terminator[i] >> 0) & 1); // Blue LSB
        pixel[1] = (pixel[1] & ~1) | ((message_with_terminator[i] >> 1) & 1); // Green LSB
        pixel[2] = (pixel[2] & ~1) | ((message_with_terminator[i] >> 2) & 1); // Red LSB

        fseek(image, -3, SEEK_CUR); // Move back to the pixel position
        fwrite(pixel, sizeof(unsigned char), 3, image); // Write modified pixel
    }

    fclose(image);
    printf("Message hidden successfully! 🎉🤫\n");
}

void extract_message_from_image(const char *image_path) {
    FILE *image = fopen(image_path, "rb");
    if (!image) {
        perror("Failed to open image");
        exit(1);
    }

    BITMAPFILEHEADER bfh;
    fread(&bfh, sizeof(BITMAPFILEHEADER), 1, image);
    BITMAPINFOHEADER bih;
    fread(&bih, sizeof(BITMAPINFOHEADER), 1, image);

    if (bih.biBitCount != 24) {
        fprintf(stderr, "Only 24-bit BMP files are supported!\n");
        fclose(image);
        return;
    }

    fseek(image, bfh.bfOffBits, SEEK_SET);

    char extracted_message[1024] = {0};
    int i = 0;

    while (i < sizeof(extracted_message) - 1) {
        unsigned char pixel[3];
        fread(pixel, sizeof(unsigned char), 3, image); // Read pixel

        // Extracting the message from the LSBs
        char c = 0;
        c |= (pixel[0] & 1) << 0; // Blue LSB
        c |= (pixel[1] & 1) << 1; // Green LSB
        c |= (pixel[2] & 1) << 2; // Red LSB

        if (c == '\0') break; // Termination
        extracted_message[i++] = c;
    }

    fclose(image);
    printf("Extracted message: %s\n", extracted_message);
}

int main() {
    const char *image_path = "sample.bmp";
    const char *hidden_message = "Shhh... It's a secret!";

    printf("Hiding message...\n");
    hide_message_into_image(image_path, hidden_message);

    printf("Extracting message...\n");
    extract_message_from_image(image_path);

    return 0;
}