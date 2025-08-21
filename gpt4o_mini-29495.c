//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATH 256

// Structure for a PGM image
typedef struct {
    int width;
    int height;
    unsigned char *data;
} PGMImage;

// Function to read PGM file
PGMImage *readPGM(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    char format[3];
    fscanf(file, "%2s", format);
    if (strcmp(format, "P5") != 0) {
        fclose(file);
        printf("Unsupported PGM format\n");
        return NULL;
    }

    int width, height, maxval;
    fscanf(file, "%d %d %d", &width, &height, &maxval);
    fgetc(file); // Read the newline character after maxval

    PGMImage *img = malloc(sizeof(PGMImage));
    img->width = width;
    img->height = height;
    img->data = malloc(width * height);

    fread(img->data, sizeof(unsigned char), width * height, file);
    fclose(file);
    return img;
}

// Function to write PGM file
void writePGM(const char *filename, PGMImage *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    fprintf(file, "P5\n%d %d\n255\n", img->width, img->height);
    fwrite(img->data, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
}

// Function to embed watermark into a main image
void embedWatermark(PGMImage *mainImg, PGMImage *watermark, int xOffset, int yOffset) {
    for (int y = 0; y < watermark->height; y++) {
        for (int x = 0; x < watermark->width; x++) {
            int mainX = x + xOffset;
            int mainY = y + yOffset;

            if (mainX < mainImg->width && mainY < mainImg->height) {
                // Blend the watermark pixel into the main image
                mainImg->data[mainY * mainImg->width + mainX] = 
                    (mainImg->data[mainY * mainImg->width + mainX] + watermark->data[y * watermark->width + x]) / 2;
            }
        }
    }
}

// Function to extract watermark from the main image
PGMImage *extractWatermark(PGMImage *mainImg, PGMImage *originalImg, int xOffset, int yOffset) {
    PGMImage *extracted = malloc(sizeof(PGMImage));
    extracted->width = originalImg->width;
    extracted->height = originalImg->height;
    extracted->data = malloc(originalImg->width * originalImg->height);

    for (int y = 0; y < extracted->height; y++) {
        for (int x = 0; x < extracted->width; x++) {
            int mainX = x + xOffset;
            int mainY = y + yOffset;

            if (mainX < mainImg->width && mainY < mainImg->height) {
                // Extract the watermark pixel by subtracting the original image
                extracted->data[y * extracted->width + x] = 
                    mainImg->data[mainY * mainImg->width + mainX] - originalImg->data[y * originalImg->width + x];
            }
        }
    }
    return extracted;
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 5) {
        printf("Usage: %s <main_pgm_file> <watermark_pgm_file> <output_pgm_file> <output_extracted_pgm_file>\n", argv[0]);
        return 1;
    }

    PGMImage *mainImg = readPGM(argv[1]);
    PGMImage *watermark = readPGM(argv[2]);
    if (!mainImg || !watermark) {
        return 1;
    }

    embedWatermark(mainImg, watermark, 50, 50); // Embed watermark at (50,50)

    writePGM(argv[3], mainImg); // Write watermarked image
    PGMImage *extractedWatermark = extractWatermark(mainImg, watermark, 50, 50);
    writePGM(argv[4], extractedWatermark); // Write extracted watermark

    // Clean up
    free(mainImg->data);
    free(mainImg);
    free(watermark->data);
    free(watermark);
    free(extractedWatermark->data);
    free(extractedWatermark);

    printf("Watermarking and extraction completed successfully!\n");
    return 0;
}