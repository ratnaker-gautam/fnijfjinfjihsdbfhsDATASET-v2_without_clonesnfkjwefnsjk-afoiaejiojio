//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_IMAGE_WIDTH 1024
#define MAX_IMAGE_HEIGHT 1024

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} pixel;

typedef struct {
    int width;
    int height;
    pixel *data;
} image;

image *read_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 1, 54, file) != 54) {
        fprintf(stderr, "Error: could not read header from file '%s'\n", filename);
        fclose(file);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file '%s' is not a valid BMP file\n", filename);
        fclose(file);
        return NULL;
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    image *image = malloc(sizeof(image));
    if (image == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(file);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->data = malloc(width * height * sizeof(pixel));
    if (image->data == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        free(image);
        fclose(file);
        return NULL;
    }

    // Read the image data
    if (fread(image->data, 1, width * height * sizeof(pixel), file) != width * height * sizeof(pixel)) {
        fprintf(stderr, "Error: could not read image data from file '%s'\n", filename);
        free(image->data);
        free(image);
        fclose(file);
        return NULL;
    }

    fclose(file);
    return image;
}

void write_image(const char *filename, const image *image) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        return;
    }

    // Write the header
    unsigned char header[54];
    header[0] = 'B';
    header[1] = 'M';
    *(int *)&header[2] = 54 + image->width * image->height * sizeof(pixel);
    *(int *)&header[10] = 54;
    *(int *)&header[14] = 40;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    *(short *)&header[26] = 1;
    *(short *)&header[28] = 24;
    *(int *)&header[30] = 0;
    *(int *)&header[34] = image->width * image->height * sizeof(pixel);
    *(int *)&header[38] = 0;
    *(int *)&header[42] = 0;
    *(int *)&header[46] = 0;
    *(int *)&header[50] = 0;

    if (fwrite(header, 1, 54, file) != 54) {
        fprintf(stderr, "Error: could not write header to file '%s'\n", filename);
        fclose(file);
        return;
    }

    // Write the image data
    if (fwrite(image->data, 1, image->width * image->height * sizeof(pixel), file) != image->width * image->height * sizeof(pixel)) {
        fprintf(stderr, "Error: could not write image data to file '%s'\n", filename);
        fclose(file);
        return;
    }

    fclose(file);
}

void embed_watermark(image *image, const char *watermark) {
    int watermark_length = strlen(watermark);

    // Convert the watermark to an array of bytes
    unsigned char *watermark_bytes = malloc(watermark_length);
    for (int i = 0; i < watermark_length; i++) {
        watermark_bytes[i] = watermark[i];
    }

    // Embed the watermark in the image
    for (int i = 0; i < watermark_length; i++) {
        // Get the current pixel
        pixel *pixel = &image->data[i];

        // Embed the watermark bit in the least significant bit of the red channel
        pixel->red = (pixel->red & 0xfe) | (watermark_bytes[i] & 0x01);
    }

    free(watermark_bytes);
}

char *extract_watermark(const image *image) {
    int watermark_length = image->width * image->height;

    // Allocate memory for the watermark
    char *watermark = malloc(watermark_length + 1);
    if (watermark == NULL) {
        fprintf(stderr, "Error: could not allocate memory for watermark\n");
        return NULL;
    }

    // Extract the watermark from the image
    for (int i = 0; i < watermark_length; i++) {
        // Get the current pixel
        pixel *pixel = &image->data[i];

        // Extract the watermark bit from the least significant bit of the red channel
        watermark[i] = (pixel->red & 0x01) + '0';
    }

    watermark[watermark_length] = '\0';

    return watermark;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image> <output image>\n", argv[0]);
        return 1;
    }

    // Read the input image
    image *image = read_image(argv[1]);
    if (image == NULL) {
        return 1;
    }

    // Embed the watermark in the image
    embed_watermark(image, "This is a watermark");

    // Write the output image
    write_image(argv[2], image);

    // Free the image data
    free(image->data);
    free(image);

    return 0;
}