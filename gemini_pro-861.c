//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct {
    unsigned char r, g, b;
} RGB;

typedef struct {
    int width, height;
    RGB pixels[MAX_WIDTH][MAX_HEIGHT];
} Image;

void read_image(const char *filename, Image *image) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    // Read the header
    unsigned char header[14];
    fread(header, 1, 14, file);

    // Check if the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file is not a BMP file\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    // Read the image dimensions
    image->width = *(int *)&header[18];
    image->height = *(int *)&header[22];

    // Read the image data
    fread(image->pixels, 1, image->width * image->height * 3, file);

    fclose(file);
}

void write_image(const char *filename, const Image *image) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    // Write the header
    unsigned char header[14] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0,
        54, 0, 0, 0, 0, 0,
    };
    *(int *)&header[2] = image->width * image->height * 3 + 14;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    fwrite(header, 1, 14, file);

    // Write the image data
    fwrite(image->pixels, 1, image->width * image->height * 3, file);

    fclose(file);
}

void convert_image_to_ascii(const Image *image, char *ascii_art) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            // Convert the pixel to a grayscale value
            int grayscale = (image->pixels[i][j].r + image->pixels[i][j].g + image->pixels[i][j].b) / 3;

            // Map the grayscale value to an ASCII character
            char c;
            if (grayscale < 32) {
                c = '@';
            } else if (grayscale < 64) {
                c = '%';
            } else if (grayscale < 96) {
                c = '#';
            } else if (grayscale < 128) {
                c = '*';
            } else if (grayscale < 160) {
                c = '+';
            } else if (grayscale < 192) {
                c = '=';
            } else {
                c = ' ';
            }

            // Append the ASCII character to the output string
            ascii_art[i * image->width + j] = c;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_image.bmp> <output_ascii_art.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read the input image
    Image image;
    read_image(argv[1], &image);

    // Convert the image to ASCII art
    char ascii_art[image.width * image.height + 1];
    convert_image_to_ascii(&image, ascii_art);

    // Write the ASCII art to a file
    FILE *file = fopen(argv[2], "w");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", argv[2]);
        return EXIT_FAILURE;
    }
    fprintf(file, "%s", ascii_art);
    fclose(file);

    return EXIT_SUCCESS;
}