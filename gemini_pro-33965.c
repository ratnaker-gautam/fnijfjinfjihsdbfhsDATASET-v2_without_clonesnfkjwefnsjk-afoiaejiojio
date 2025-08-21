//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the pixel structure
typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} pixel;

// Read an image from a file
pixel** read_image(char *filename, int *width, int *height) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, sizeof(unsigned char), 54, file) != 54) {
        fprintf(stderr, "Error reading header from file %s\n", filename);
        fclose(file);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file %s is not a valid BMP file\n", filename);
        fclose(file);
        return NULL;
    }

    // Get the width and height of the image
    *width = *(int*)&header[18];
    *height = *(int*)&header[22];

    // Allocate memory for the image data
    pixel **image = malloc(sizeof(pixel*) * *height);
    for (int i = 0; i < *height; i++) {
        image[i] = malloc(sizeof(pixel) * *width);
    }

    // Read the image data
    if (fread(image[0], sizeof(pixel), *width * *height, file) != *width * *height) {
        fprintf(stderr, "Error reading image data from file %s\n", filename);
        fclose(file);
        return NULL;
    }

    // Close the file
    fclose(file);

    // Return the image data
    return image;
}

// Write an image to a file
void write_image(char *filename, pixel **image, int width, int height) {
    // Open the file
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return;
    }

    // Write the header
    unsigned char header[54];
    header[0] = 'B';
    header[1] = 'M';
    *(int*)&header[2] = 54 + width * height * 3;
    *(int*)&header[10] = 54;
    *(int*)&header[14] = 40;
    *(int*)&header[18] = width;
    *(int*)&header[22] = height;
    *(short*)&header[26] = 1;
    *(short*)&header[28] = 24;
    *(int*)&header[30] = 0;
    *(int*)&header[34] = width * height * 3;
    *(int*)&header[38] = 0;
    *(int*)&header[42] = 0;
    *(int*)&header[46] = 0;
    *(int*)&header[50] = 0;
    if (fwrite(header, sizeof(unsigned char), 54, file) != 54) {
        fprintf(stderr, "Error writing header to file %s\n", filename);
        fclose(file);
        return;
    }

    // Write the image data
    if (fwrite(image[0], sizeof(pixel), width * height, file) != width * height) {
        fprintf(stderr, "Error writing image data to file %s\n", filename);
        fclose(file);
        return;
    }

    // Close the file
    fclose(file);
}

// Flip an image horizontally
void flip_image_horizontally(pixel **image, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width / 2; j++) {
            pixel temp = image[i][j];
            image[i][j] = image[i][width - j - 1];
            image[i][width - j - 1] = temp;
        }
    }
}

// Flip an image vertically
void flip_image_vertically(pixel **image, int width, int height) {
    for (int i = 0; i < height / 2; i++) {
        for (int j = 0; j < width; j++) {
            pixel temp = image[i][j];
            image[i][j] = image[height - i - 1][j];
            image[height - i - 1][j] = temp;
        }
    }
}

// Change the brightness of an image
void change_brightness(pixel **image, int width, int height, int brightness) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            image[i][j].red = (image[i][j].red + brightness) > 255 ? 255 : (image[i][j].red + brightness) < 0 ? 0 : (image[i][j].red + brightness);
            image[i][j].green = (image[i][j].green + brightness) > 255 ? 255 : (image[i][j].green + brightness) < 0 ? 0 : (image[i][j].green + brightness);
            image[i][j].blue = (image[i][j].blue + brightness) > 255 ? 255 : (image[i][j].blue + brightness) < 0 ? 0 : (image[i][j].blue + brightness);
        }
    }
}

// Change the contrast of an image
void change_contrast(pixel **image, int width, int height, int contrast) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            image[i][j].red = (image[i][j].red - 128) * contrast / 128 + 128;
            image[i][j].green = (image[i][j].green - 128) * contrast / 128 + 128;
            image[i][j].blue = (image[i][j].blue - 128) * contrast / 128 + 128;
        }
    }
}

// Main function
int main(int argc, char **argv) {
    // Check if the user has provided enough arguments
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input image> <output image>\n", argv[0]);
        return 1;
    }

    // Read the input image
    int width, height;
    pixel **image = read_image(argv[1], &width, &height);
    if (image == NULL) {
        return 1;
    }

    // Flip the image horizontally
    flip_image_horizontally(image, width, height);

    // Flip the image vertically
    flip_image_vertically(image, width, height);

    // Change the brightness of the image
    change_brightness(image, width, height, 50);

    // Change the contrast of the image
    change_contrast(image, width, height, 150);

    // Write the output image
    write_image(argv[2], image, width, height);

    // Free the memory allocated for the image
    for (int i = 0; i < height; i++) {
        free(image[i]);
    }
    free(image);

    return 0;
}