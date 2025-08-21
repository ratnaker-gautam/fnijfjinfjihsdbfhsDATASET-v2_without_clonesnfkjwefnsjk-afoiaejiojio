//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PIXEL_VALUE 255

typedef struct {
    int width;
    int height;
    unsigned char **pixels;
} Image;

// Function to load PGM image
Image *load_pgm(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file");
        return NULL;
    }

    Image *img = malloc(sizeof(Image));
    char buffer[16];
    fgets(buffer, sizeof(buffer), file); // read the image format
    if (strcmp(buffer, "P5\n") != 0) {
        fprintf(stderr, "Unsupported PGM format.\n");
        free(img);
        fclose(file);
        return NULL;
    }

    fscanf(file, "%d %d", &img->width, &img->height);
    int maxVal;
    fscanf(file, "%d", &maxVal);
    fgetc(file); // read the newline character after the max value

    img->pixels = malloc(img->height * sizeof(unsigned char *));
    for (int i = 0; i < img->height; i++) {
        img->pixels[i] = malloc(img->width * sizeof(unsigned char));
        fread(img->pixels[i], sizeof(unsigned char), img->width, file);
    }

    fclose(file);
    return img;
}

// Function to save PGM image
void save_pgm(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    fprintf(file, "P5\n%d %d\n%d\n", img->width, img->height, MAX_PIXEL_VALUE);
    for (int i = 0; i < img->height; i++) {
        fwrite(img->pixels[i], sizeof(unsigned char), img->width, file);
    }

    fclose(file);
}

// Function to embed watermark into image
void embed_watermark(Image *img, const char *watermark) {
    int wmLength = strlen(watermark);
    int count = 0;

    for (int y = 0; y < img->height && count < wmLength; y++) {
        for (int x = 0; x < img->width && count < wmLength; x++) {
            // Get the pixel value
            unsigned char pixel = img->pixels[y][x];

            // Clear the least significant bit
            pixel &= 0xFE;

            // Set the LSB to the watermark bit (0 or 1)
            if ((watermark[count] & 1) == 1) {
                pixel |= 0x01; // Set LSB to 1
            }
            img->pixels[y][x] = pixel;

            count++;
        }
    }
}

// Function to extract watermark from image
void extract_watermark(Image *img, char *output, int wmLength) {
    int count = 0;

    for (int y = 0; y < img->height && count < wmLength; y++) {
        for (int x = 0; x < img->width && count < wmLength; x++) {
            // Get the pixel value and read the LSB
            unsigned char pixel = img->pixels[y][x];
            output[count] = (pixel & 0x01) + '0'; // Convert to char ('0' or '1')
            count++;
        }
    }
    output[count] = '\0'; // Null-terminate the string
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input.pgm> <output.pgm> <watermark>\n", argv[0]);
        return 1;
    }

    const char *inputFile = argv[1];
    const char *outputFile = argv[2];
    const char *watermark = argv[3];

    // Load the image
    Image *img = load_pgm(inputFile);
    if (!img) {
        return 1;
    }

    // Embed the watermark
    embed_watermark(img, watermark);
    save_pgm(outputFile, img);

    // Prepare buffer for extracting watermark
    char extracted[256];
    extract_watermark(img, extracted, strlen(watermark));

    printf("Watermark extracted: %s\n", extracted);

    // Cleanup
    for (int i = 0; i < img->height; i++) {
        free(img->pixels[i]);
    }
    free(img->pixels);
    free(img);

    return 0;
}