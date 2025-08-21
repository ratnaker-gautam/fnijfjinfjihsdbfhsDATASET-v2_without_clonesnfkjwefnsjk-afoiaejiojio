//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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

image *load_image(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        exit(1);
    }

    // Read the header
    unsigned char header[14];
    fread(header, sizeof(header), 1, fp);

    // Check if the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file is not a BMP file\n");
        exit(1);
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    image *image = malloc(sizeof(image));
    image->width = width;
    image->height = height;
    image->data = malloc(width * height * sizeof(pixel));

    // Read the image data
    fread(image->data, sizeof(pixel), width * height, fp);

    // Close the file
    fclose(fp);

    return image;
}

void save_image(image *image, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        exit(1);
    }

    // Write the header
    unsigned char header[14];
    header[0] = 'B';
    header[1] = 'M';
    *(int *)&header[2] = sizeof(header) + image->width * image->height * sizeof(pixel);
    *(int *)&header[6] = 0;
    *(int *)&header[10] = sizeof(header);
    *(int *)&header[14] = image->width;
    *(int *)&header[18] = image->height;
    *(short *)&header[22] = 1;
    *(short *)&header[24] = 24;
    *(int *)&header[26] = 0;
    *(int *)&header[30] = 0;
    *(int *)&header[34] = 0;
    *(int *)&header[38] = 0;

    fwrite(header, sizeof(header), 1, fp);

    // Write the image data
    fwrite(image->data, sizeof(pixel), image->width * image->height, fp);

    // Close the file
    fclose(fp);
}

void flip_image(image *image) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width / 2; j++) {
            pixel tmp = image->data[i * image->width + j];
            image->data[i * image->width + j] = image->data[i * image->width + image->width - j - 1];
            image->data[i * image->width + image->width - j - 1] = tmp;
        }
    }
}

void change_brightness_contrast(image *image, float brightness, float contrast) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            pixel *pixel = &image->data[i * image->width + j];
            pixel->red = brightness * pixel->red + contrast;
            pixel->green = brightness * pixel->green + contrast;
            pixel->blue = brightness * pixel->blue + contrast;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Load the image
    image *image = load_image(argv[1]);

    // Flip the image
    flip_image(image);

    // Change the brightness and contrast
    change_brightness_contrast(image, 1.2, 10);

    // Save the image
    save_image(image, "output.bmp");

    // Free the image data
    free(image->data);
    free(image);

    return 0;
}