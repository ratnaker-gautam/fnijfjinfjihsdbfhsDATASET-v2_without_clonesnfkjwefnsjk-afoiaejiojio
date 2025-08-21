//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 512
#define MAX_HEIGHT 512

typedef struct {
    int width;
    int height;
    unsigned char pixels[MAX_HEIGHT][MAX_WIDTH];
} Image;

void readPGM(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Cannot open file");
        exit(EXIT_FAILURE);
    }

    char format[3];
    fscanf(file, "%2s", format);
    if (strcmp(format, "P5") != 0) {
        fprintf(stderr, "Invalid PGM file format.\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    fscanf(file, "%d %d", &img->width, &img->height);
    fgetc(file); // Read the newline after dimensions
    fread(img->pixels, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
}

void writePGM(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Cannot open file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "P5\n%d %d\n255\n", img->width, img->height);
    fwrite(img->pixels, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
}

void embedWatermark(Image *img, const char *watermark) {
    int len = strlen(watermark);
    int watermarkIndex = 0;

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            if (watermarkIndex < len) {
                unsigned char newPixel = (img->pixels[y][x] & ~1) | (watermark[watermarkIndex] & 1);
                img->pixels[y][x] = newPixel;
                watermarkIndex++;
            }
            if (watermarkIndex >= len) return;
        }
    }
}

void extractWatermark(Image *img, char *watermark, int maxLen) {
    int watermarkIndex = 0;

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            if (watermarkIndex < maxLen) {
                watermark[watermarkIndex] = (img->pixels[y][x] & 1) + '0';
                watermarkIndex++;
            }
            if (watermarkIndex >= maxLen) return;
        }
    }
    watermark[watermarkIndex] = '\0'; // Null terminate the string
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <input.pgm> <output.pgm> <watermark>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Image img;
    readPGM(argv[1], &img);

    printf("Original Image Size: %dx%d\n", img.width, img.height);

    // Embedding watermark
    embedWatermark(&img, argv[3]);
    writePGM(argv[2], &img);
    printf("Watermark embedded and image saved as %s\n", argv[2]);

    // Extracting watermark
    char extractedWatermark[256];
    extractWatermark(&img, extractedWatermark, sizeof(extractedWatermark) - 1);
    printf("Extracted Watermark: %s\n", extractedWatermark);

    return EXIT_SUCCESS;
}