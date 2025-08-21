//GPT-4o-mini DATASET v1.0 Category: Image Steganography ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(push, 1)

typedef struct {
    unsigned short bfType;
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;
} BMPFileHeader;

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
} BMPInfoHeader;

#pragma pack(pop)

void hide_message_in_bitmap(const char* image_path, const char* message) {
    FILE *image_file = fopen(image_path, "rb+");
    if (image_file == NULL) {
        printf("Error opening image file.\n");
        return;
    }

    BMPFileHeader bmp_file_header;
    BMPInfoHeader bmp_info_header;

    fread(&bmp_file_header, sizeof(BMPFileHeader), 1, image_file);
    fread(&bmp_info_header, sizeof(BMPInfoHeader), 1, image_file);

    // Check if the bitmap is 24 bits
    if (bmp_info_header.biBitCount != 24) {
        printf("Only 24-bit BMP images are supported.\n");
        fclose(image_file);
        return;
    }

    // Move file pointer to where pixel data starts
    fseek(image_file, bmp_file_header.bfOffBits, SEEK_SET);

    // Prepare the message for hiding
    size_t message_length = strlen(message);
    char message_with_eof[message_length + 1];
    strcpy(message_with_eof, message);
    message_with_eof[message_length] = '\0'; // EOF

    // Confirm if image has enough pixels
    size_t total_pixels = bmp_info_header.biWidth * bmp_info_header.biHeight;
    if (total_pixels < message_length) {
        printf("Image is too small to hide the message.\n");
        fclose(image_file);
        return;
    }

    // Hide the message
    for (size_t i = 0; i < message_length; i++) {
        unsigned char pixel[3];
        fread(pixel, sizeof(unsigned char), 3, image_file);
        pixel[0] = (pixel[0] & 0xFE) | ((message_with_eof[i] >> 7) & 0x01); // LSB
        fseek(image_file, -3, SEEK_CUR);
        fwrite(pixel, sizeof(unsigned char), 3, image_file);
    }

    fclose(image_file);
    printf("Message hidden successfully!\n");
}

void extract_message_from_bitmap(const char* image_path) {
    FILE *image_file = fopen(image_path, "rb");
    if (image_file == NULL) {
        printf("Error opening image file.\n");
        return;
    }

    BMPFileHeader bmp_file_header;
    BMPInfoHeader bmp_info_header;

    fread(&bmp_file_header, sizeof(BMPFileHeader), 1, image_file);
    fread(&bmp_info_header, sizeof(BMPInfoHeader), 1, image_file);

    // Only support 24-bit BMP images
    if (bmp_info_header.biBitCount != 24) {
        printf("Only 24-bit BMP images are supported.\n");
        fclose(image_file);
        return;
    }

    // Move file pointer to where pixel data starts
    fseek(image_file, bmp_file_header.bfOffBits, SEEK_SET);

    // Extract the message
    char extracted_message[256] = {0};
    for (size_t i = 0; i < 256; i++) {
        unsigned char pixel[3];
        fread(pixel, sizeof(unsigned char), 3, image_file);
        if (feof(image_file)) {
            break;
        }
        extracted_message[i] = (pixel[0] & 0x01) << 7; // Get LSB
        if (i > 0) {
            extracted_message[i] |= (pixel[0] & 0x01);
        }
    }

    printf("Extracted message: %s\n", extracted_message);
    fclose(image_file);
}

int main() {
    const char *image_path = "image.bmp";
    const char *secret_message = "Hello, Steganography World!";

    hide_message_in_bitmap(image_path, secret_message);
    extract_message_from_bitmap(image_path);

    return 0;
}