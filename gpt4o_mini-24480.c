//GPT-4o-mini DATASET v1.0 Category: Image Classification system ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#pragma pack(push, 1) // Ensure structure alignment
typedef struct {
    uint16_t bfType;        // BMP file type
    uint32_t bfSize;        // Size of the BMP file in bytes
    uint16_t bfReserved1;   // Reserved; must be 0
    uint16_t bfReserved2;   // Reserved; must be 0
    uint32_t bfOffBits;     // Offset to start of pixel data
} BITMAPFILEHEADER;

typedef struct {
    uint32_t biSize;         // Size of this header
    int32_t  biWidth;        // Width of the image
    int32_t  biHeight;       // Height of the image
    uint16_t biPlanes;       // Number of color planes
    uint16_t biBitCount;     // Bits per pixel
    uint32_t biCompression;   // Compression type
    uint32_t biSizeImage;    // Image size in bytes
    int32_t  biXPelsPerMeter;  // X pixels per meter
    int32_t  biYPelsPerMeter;  // Y pixels per meter
    uint32_t biClrUsed;      // Number of colors in the palette
    uint32_t biClrImportant;  // Important colors
} BITMAPINFOHEADER;
#pragma pack(pop)

typedef struct {
    uint8_t r, g, b; // RGB color
} Pixel;

void classifyImage(int avgIntensity) {
    if (avgIntensity < 85) {
        printf("This image is dark.\n");
    } else if (avgIntensity < 170) {
        printf("This image is medium-light.\n");
    } else {
        printf("This image is bright.\n");
    }
}

Pixel *loadBMP(const char *filename, int *width, int *height) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Could not open file");
        return NULL;
    }

    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;

    fread(&fileHeader, sizeof(BITMAPFILEHEADER), 1, file);
    fread(&infoHeader, sizeof(BITMAPINFOHEADER), 1, file);

    *width = infoHeader.biWidth;
    *height = infoHeader.biHeight;

    if (fileHeader.bfType != 0x4D42) { // Check if the file is a BMP
        printf("Not a valid BMP file.\n");
        fclose(file);
        return NULL;
    }

    fseek(file, fileHeader.bfOffBits, SEEK_SET);

    Pixel *pixels = malloc(sizeof(Pixel) * (*width) * (*height));
    if (!pixels) {
        perror("Unable to allocate memory for pixels");
        fclose(file);
        return NULL;
    }

    fread(pixels, sizeof(Pixel), (*width) * (*height), file);
    fclose(file);

    return pixels;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image.bmp>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int width, height;
    Pixel *pixels = loadBMP(argv[1], &width, &height);
    if (!pixels) {
        return EXIT_FAILURE;
    }

    long totalIntensity = 0;
    for (int i = 0; i < width * height; i++) {
        totalIntensity += (pixels[i].r + pixels[i].g + pixels[i].b) / 3;
    }

    int avgIntensity = totalIntensity / (width * height);
    printf("Average pixel intensity: %d\n", avgIntensity);
    classifyImage(avgIntensity);

    free(pixels);
    return EXIT_SUCCESS;
}