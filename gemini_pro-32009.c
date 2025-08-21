//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: brave
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// A brave attempt to implement some basic image processing tasks

// Flip an image horizontally
void flip_horizontal(unsigned char *image, int width, int height) {
    for (int y = 0; y < height; y++) {
        int start = y * width;
        for (int x = 0; x < width / 2; x++) {
            unsigned char temp = image[start + x];
            image[start + x] = image[start + width - x - 1];
            image[start + width - x - 1] = temp;
        }
    }
}

// Flip an image vertically
void flip_vertical(unsigned char *image, int width, int height) {
    for (int y = 0; y < height / 2; y++) {
        memcpy(&image[y * width], &image[(height - y - 1) * width], width);
    }
}

// Change the brightness of an image
void change_brightness(unsigned char *image, int width, int height, int brightness) {
    for (int y = 0; y < height; y++) {
        int start = y * width;
        for (int x = 0; x < width; x++) {
            int pixel = image[start + x];
            pixel += brightness;
            if (pixel < 0) pixel = 0;
            if (pixel > 255) pixel = 255;
            image[start + x] = pixel;
        }
    }
}

// Change the contrast of an image
void change_contrast(unsigned char *image, int width, int height, float contrast) {
    for (int y = 0; y < height; y++) {
        int start = y * width;
        for (int x = 0; x < width; x++) {
            int pixel = image[start + x];
            pixel -= 128;
            pixel *= contrast;
            pixel += 128;
            if (pixel < 0) pixel = 0;
            if (pixel > 255) pixel = 255;
            image[start + x] = pixel;
        }
    }
}

// Load an image from a file
unsigned char *load_image(const char *filename, int *width, int *height) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        fprintf(stderr, "Error: could not read header from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check if the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file %s is not a BMP file\n", filename);
        fclose(fp);
        return NULL;
    }

    // Get the width and height of the image
    *width = *(int *)&header[18];
    *height = *(int *)&header[22];

    // Allocate memory for the image data
    unsigned char *image = (unsigned char *)malloc(*width * *height);
    if (!image) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(image, 1, *width * *height, fp) != *width * *height) {
        fprintf(stderr, "Error: could not read image data from file %s\n", filename);
        fclose(fp);
        free(image);
        return NULL;
    }

    fclose(fp);
    return image;
}

// Save an image to a file
void save_image(const char *filename, unsigned char *image, int width, int height) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    // Write the header
    unsigned char header[54] = {
        0x42, 0x4D, 0x36, 0x48, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x36, 0x48, 0x00, 0x00, 0x00, 0x28,
        0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00,
        0x00, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00};

    *(int *)&header[18] = width;
    *(int *)&header[22] = height;

    if (fwrite(header, 1, 54, fp) != 54) {
        fprintf(stderr, "Error: could not write header to file %s\n", filename);
        fclose(fp);
        return;
    }

    // Write the image data
    if (fwrite(image, 1, width * height, fp) != width * height) {
        fprintf(stderr, "Error: could not write image data to file %s\n", filename);
        fclose(fp);
        return;
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "USAGE: %s <image file>\n", argv[0]);
        return 1;
    }

    // Load the image
    int width, height;
    unsigned char *image = load_image(argv[1], &width, &height);
    if (!image) {
        return 1;
    }

    // Flip the image horizontally
    flip_horizontal(image, width, height);

    // Flip the image vertically
    flip_vertical(image, width, height);

    // Change the brightness of the image
    change_brightness(image, width, height, 50);

    // Change the contrast of the image
    change_contrast(image, width, height, 1.5);

    // Save the image
    save_image("output.bmp", image, width, height);

    // Free the image data
    free(image);

    return 0;
}