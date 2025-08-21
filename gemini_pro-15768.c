//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent an image
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Function to read an image from a file
Image *read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Read the header information
    unsigned char header[54];
    if (fread(header, sizeof(header), 1, fp) != 1) {
        perror("Error reading header");
        fclose(fp);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: Invalid BMP file\n");
        fclose(fp);
        return NULL;
    }

    // Get the image dimensions
    int width = header[18] + (header[19] << 8);
    int height = header[22] + (header[23] << 8);

    // Allocate memory for the image data
    unsigned char *data = malloc(width * height * 3);
    if (data == NULL) {
        perror("Error allocating memory");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(data, width * height * 3, 1, fp) != 1) {
        perror("Error reading image data");
        fclose(fp);
        free(data);
        return NULL;
    }

    fclose(fp);

    // Create the image structure
    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        perror("Error allocating memory");
        free(data);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->data = data;

    return image;
}

// Function to write an image to a file
void write_image(const char *filename, Image *image) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the header information
    unsigned char header[54] = {
        'B', 'M',                   // Magic number
        0, 0, 0, 0,                 // File size (in bytes)
        0, 0, 0, 0,                 // Reserved
        54, 0, 0, 0,                 // Offset to image data
        40, 0, 0, 0,                 // Size of DIB header (in bytes)
        image->width, 0, 0, 0,        // Width of image (in pixels)
        image->height, 0, 0, 0,       // Height of image (in pixels)
        1, 0,                        // Number of color planes
        24, 0,                       // Number of bits per pixel
        0, 0, 0, 0,                 // Compression type
        image->width * image->height * 3, 0, 0, 0, // Image size (in bytes)
        0, 0, 0, 0,                 // Horizontal resolution (in pixels per meter)
        0, 0, 0, 0,                 // Vertical resolution (in pixels per meter)
        0, 0, 0, 0,                 // Number of colors in palette
        0, 0, 0, 0                  // Number of important colors
    };

    fwrite(header, sizeof(header), 1, fp);

    // Write the image data
    fwrite(image->data, image->width * image->height * 3, 1, fp);

    fclose(fp);
}

// Function to flip an image vertically
void flip_vertically(Image *image) {
    for (int i = 0; i < image->height / 2; i++) {
        for (int j = 0; j < image->width; j++) {
            unsigned char temp = image->data[i * image->width * 3 + j * 3];
            image->data[i * image->width * 3 + j * 3] = image->data[(image->height - i - 1) * image->width * 3 + j * 3];
            image->data[(image->height - i - 1) * image->width * 3 + j * 3] = temp;
        }
    }
}

// Function to flip an image horizontally
void flip_horizontally(Image *image) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width / 2; j++) {
            unsigned char temp = image->data[i * image->width * 3 + j * 3];
            image->data[i * image->width * 3 + j * 3] = image->data[i * image->width * 3 + (image->width - j - 1) * 3];
            image->data[i * image->width * 3 + (image->width - j - 1) * 3] = temp;
        }
    }
}

// Function to change the brightness and contrast of an image
void adjust_brightness_contrast(Image *image, double brightness, double contrast) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            for (int k = 0; k < 3; k++) {
                double pixel = image->data[i * image->width * 3 + j * 3 + k];
                pixel = (pixel - 127.5) * contrast + 127.5;
                pixel = pixel + brightness;
                if (pixel < 0) pixel = 0;
                if (pixel > 255) pixel = 255;
                image->data[i * image->width * 3 + j * 3 + k] = pixel;
            }
        }
    }
}

int main() {
    // Read the input image
    Image *image = read_image("input.bmp");
    if (image == NULL) {
        return 1;
    }

    // Flip the image vertically
    flip_vertically(image);

    // Flip the image horizontally
    flip_horizontally(image);

    // Change the brightness and contrast of the image
    adjust_brightness_contrast(image, 50, 1.5);

    // Write the output image
    write_image("output.bmp", image);

    // Free the image data
    free(image->data);
    free(image);

    return 0;
}