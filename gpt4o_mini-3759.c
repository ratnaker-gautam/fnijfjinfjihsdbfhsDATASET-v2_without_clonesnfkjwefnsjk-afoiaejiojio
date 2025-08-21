//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct {
    uint16_t bfType;       // BMP file type
    uint32_t bfSize;       // Size of the BMP file in bytes
    uint16_t bfReserved1;  // Reserved; must be 0
    uint16_t bfReserved2;  // Reserved; must be 0
    uint32_t bfOffBits;    // Offset from the beginning of the file to the pixel array
} BITMAPFILEHEADER;

typedef struct {
    uint32_t biSize;            // Size of the info header
    int32_t  biWidth;           // Width of the image
    int32_t  biHeight;          // Height of the image
    uint16_t biPlanes;          // Number of color planes, must be 1
    uint16_t biBitCount;        // Number of bits per pixel
    uint32_t biCompression;     // Compression method
    uint32_t biSizeImage;       // Size of the raw bitmap data
    int32_t  biXPelsPerMeter;    // Horizontal resolution
    int32_t  biYPelsPerMeter;    // Vertical resolution
    uint32_t biClrUsed;         // Number of colors in color palette
    uint32_t biClrImportant;     // Important colors
} BITMAPINFOHEADER;

typedef struct {
    uint8_t blue;      // Blue value
    uint8_t green;     // Green value
    uint8_t red;       // Red value
} PIXEL;
#pragma pack(pop)

void invertColors(const char* inputFileName, const char* outputFileName) {
    FILE *inputFile = fopen(inputFileName, "rb");
    if (!inputFile) {
        fprintf(stderr, "Could not open input file: %s\n", inputFileName);
        exit(EXIT_FAILURE);
    }

    BITMAPFILEHEADER bmpFileHeader;
    fread(&bmpFileHeader, sizeof(bmpFileHeader), 1, inputFile);
    
    BITMAPINFOHEADER bmpInfoHeader;
    fread(&bmpInfoHeader, sizeof(bmpInfoHeader), 1, inputFile);
    
    if (bmpFileHeader.bfType != 0x4D42) {
        fprintf(stderr, "Not a BMP file.\n");
        fclose(inputFile);
        exit(EXIT_FAILURE);
    }

    // Move to the pixel array
    fseek(inputFile, bmpFileHeader.bfOffBits, SEEK_SET);

    int width = bmpInfoHeader.biWidth;
    int height = bmpInfoHeader.biHeight;
    int padding = (4 - (width * sizeof(PIXEL)) % 4) % 4;

    // Allocating memory for one row of pixels
    PIXEL* pixels = (PIXEL*)malloc(width * sizeof(PIXEL));
    if (!pixels) {
        fprintf(stderr, "Memory allocation failed.\n");
        fclose(inputFile);
        exit(EXIT_FAILURE);
    }

    // Create the output file
    FILE *outputFile = fopen(outputFileName, "wb");
    if (!outputFile) {
        fprintf(stderr, "Could not open output file: %s\n", outputFileName);
        free(pixels);
        fclose(inputFile);
        exit(EXIT_FAILURE);
    }

    // Write the BMP headers to the output file
    fwrite(&bmpFileHeader, sizeof(bmpFileHeader), 1, outputFile);
    fwrite(&bmpInfoHeader, sizeof(bmpInfoHeader), 1, outputFile);

    // Read, invert colors, and write pixel data
    for (int i = 0; i < height; i++) {
        fread(pixels, sizeof(PIXEL), width, inputFile);
        for (int j = 0; j < width; j++) {
            pixels[j].red = 255 - pixels[j].red;
            pixels[j].green = 255 - pixels[j].green;
            pixels[j].blue = 255 - pixels[j].blue;
        }
        fwrite(pixels, sizeof(PIXEL), width, outputFile);
        // Write padding if necessary
        for (int p = 0; p < padding; p++) {
            fputc(0, outputFile);
        }
    }

    free(pixels);
    fclose(inputFile);
    fclose(outputFile);
    printf("Inversion completed. Output file: %s\n", outputFileName);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.bmp> <output.bmp>\n", argv[0]);
        return EXIT_FAILURE;
    }

    invertColors(argv[1], argv[2]);
    return EXIT_SUCCESS;
}