//GPT-4o-mini DATASET v1.0 Category: Image Steganography ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(1) // Ensure structure packing for BMP header structures
typedef struct {
    unsigned short bfType;       // Magic identifier
    unsigned int bfSize;        // File size in bytes
    unsigned short bfReserved1;  // Not used
    unsigned short bfReserved2;  // Not used
    unsigned int bfOffBits;      // Offset to image data, bytes
} BITMAPFILEHEADER;

typedef struct {
    unsigned int biSize;        // Size of this header (in bytes)
    int biWidth;                // Width of the bitmap in pixels
    int biHeight;               // Height of the bitmap in pixels
    unsigned short biPlanes;     // Number of color planes
    unsigned short biBitCount;   // Bits per pixel
    unsigned int biCompression;   // Compression type
    unsigned int biSizeImage;     // Size of the image data in bytes
    int biXPelsPerMeter;         // Horizontal resolution
    int biYPelsPerMeter;         // Vertical resolution
    unsigned int biClrUsed;      // Number of colors in the palette
    unsigned int biClrImportant;  // Important colors
} BITMAPINFOHEADER;

void hideTextInImage(const char *imagePath, const char *messagePath, const char *outputPath) {
    FILE *imageFile = fopen(imagePath, "rb");
    if (!imageFile) {
        perror("Failed to open image file");
        exit(1);
    }

    BITMAPFILEHEADER bfh;
    fread(&bfh, sizeof(BITMAPFILEHEADER), 1, imageFile);

    BITMAPINFOHEADER bih;
    fread(&bih, sizeof(BITMAPINFOHEADER), 1, imageFile);

    // Move to the beginning of pixel data
    fseek(imageFile, bfh.bfOffBits, SEEK_SET);
    
    // Read the message from file
    FILE *messageFile = fopen(messagePath, "r");
    if (!messageFile) {
        perror("Failed to open message file");
        fclose(imageFile);
        exit(1);
    }

    char message[1024];
    fgets(message, sizeof(message), messageFile);
    fclose(messageFile);

    // Append a delimiter to signify the end of the message
    strcat(message, "##"); // Use "##" as a marker for the end of the message

    int messageLength = strlen(message);
    fseek(imageFile, bfh.bfOffBits, SEEK_SET);

    int i;
    unsigned char pixel[3]; // RGB pixel

    for (i = 0; i < messageLength; i++) {
        fread(pixel, sizeof(unsigned char), 3, imageFile);
        
        // Modify the LSB of the blue channel to insert the message
        pixel[0] = (pixel[0] & 0xFE) | ((message[i] >> 7) & 0x01); // Blue channel
        pixel[1] = (pixel[1] & 0xFE) | ((message[i] >> 6) & 0x01); // Green channel
        pixel[2] = (pixel[2] & 0xFE) | ((message[i] >> 5) & 0x01); // Red channel

        // Move back to write the modified pixel
        fseek(imageFile, -3, SEEK_CUR);
        fwrite(pixel, sizeof(unsigned char), 3, imageFile);
    }

    // Close image file and report success
    fclose(imageFile);
    printf("Message hidden in the image successfully!\n");
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <input_image.bmp> <message_file.txt> <output_image.bmp>\n", argv[0]);
        return 1;
    }

    hideTextInImage(argv[1], argv[2], argv[3]);
    return 0;
}