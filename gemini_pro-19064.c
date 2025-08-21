//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent an image
typedef struct image {
    int width;
    int height;
    unsigned char *data;
} image_t;

// Function to load an image from a file
image_t *load_image(const char *filename) {
    // Open the file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[10];
    if (fread(header, 1, 10, fp) != 10) {
        fprintf(stderr, "Error: could not read header from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check if the file is a valid PPM file
    if (header[0] != 'P' || header[1] != '6') {
        fprintf(stderr, "Error: file %s is not a valid PPM file\n", filename);
        fclose(fp);
        return NULL;
    }

    // Read the width and height of the image
    int width, height;
    if (fscanf(fp, "%d %d\n", &width, &height) != 2) {
        fprintf(stderr, "Error: could not read width and height from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Read the maximum value of a pixel
    int max_value;
    if (fscanf(fp, "%d\n", &max_value) != 1) {
        fprintf(stderr, "Error: could not read maximum value from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Allocate memory for the image data
    image_t *image = malloc(sizeof(image_t));
    if (image == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image\n");
        fclose(fp);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->data = malloc(width * height * 3);
    if (image->data == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        free(image);
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(image->data, 1, width * height * 3, fp) != width * height * 3) {
        fprintf(stderr, "Error: could not read image data from file %s\n", filename);
        free(image->data);
        free(image);
        fclose(fp);
        return NULL;
    }

    // Close the file
    fclose(fp);

    return image;
}

// Function to save an image to a file
void save_image(const image_t *image, const char *filename) {
    // Open the file
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    // Write the header
    fprintf(fp, "P6\n%d %d\n255\n", image->width, image->height);

    // Write the image data
    fwrite(image->data, 1, image->width * image->height * 3, fp);

    // Close the file
    fclose(fp);
}

// Function to flip an image vertically
void flip_image_vertical(image_t *image) {
    // Iterate over the rows of the image
    for (int i = 0; i < image->height / 2; i++) {
        // Swap the rows
        for (int j = 0; j < image->width; j++) {
            for(int k = 0; k < 3; k++){
                unsigned char tmp = image->data[i * image->width * 3 + j * 3 + k];
                image->data[i * image->width * 3 + j * 3 + k] = image->data[(image->height - i - 1) * image->width * 3 + j * 3 + k];
                image->data[(image->height - i - 1) * image->width * 3 + j * 3 + k] = tmp;
            }
        }
    }
}

// Function to flip an image horizontally
void flip_image_horizontal(image_t *image) {
    // Iterate over the columns of the image
    for (int i = 0; i < image->width / 2; i++) {
        // Swap the columns
        for (int j = 0; j < image->height; j++) {
            for(int k = 0; k < 3; k++){
                unsigned char tmp = image->data[i * 3 + j * image->width * 3 + k];
                image->data[i * 3 + j * image->width * 3 + k] = image->data[(image->width - i - 1) * 3 + j * image->width * 3 + k];
                image->data[(image->width - i - 1) * 3 + j * image->width * 3 + k] = tmp;
            }
        }
    }
}

// Function to change the brightness of an image
void change_brightness(image_t *image, int brightness) {
    // Iterate over the pixels of the image
    for (int i = 0; i < image->width * image->height; i++) {
        // Add the brightness to each color channel
        for(int k = 0; k < 3; k++){
            image->data[i * 3 + k] = image->data[i * 3 + k] + brightness;
        }
        // Clamp the color channel values to the range [0, 255]
        for(int k = 0; k < 3; k++){
            if (image->data[i * 3 + k] < 0) {
                image->data[i * 3 + k] = 0;
            } else if (image->data[i * 3 + k] > 255) {
                image->data[i * 3 + k] = 255;
            }
        }
    }
}

// Function to change the contrast of an image
void change_contrast(image_t *image, double contrast) {
    // Calculate the factor by which to multiply the contrast
    double factor = (259 * (contrast + 255)) / (255 * (259 - contrast));

    // Iterate over the pixels of the image
    for (int i = 0; i < image->width * image->height; i++) {
        // Multiply each color channel by the factor
        for(int k = 0; k < 3; k++){
            image->data[i * 3 + k] = (image->data[i * 3 + k] - 128) * factor + 128;
        }
        // Clamp the color channel values to the range [0, 255]
        for(int k = 0; k < 3; k++){
            if (image->data[i * 3 + k] < 0) {
                image->data[i * 3 + k] = 0;
            } else if (image->data[i * 3 + k] > 255) {
                image->data[i * 3 + k] = 255;
            }
        }
    }
}

// Driver function to test the image processing functions
int main() {
    // Load an image from a file
    image_t *image = load_image("image.ppm");
    if (image == NULL) {
        return 1;
    }

    // Flip the image vertically
    flip_image_vertical(image);

    // Flip the image horizontally
    flip_image_horizontal(image);

    // Change the brightness of the image
    change_brightness(image, 100);

    // Change the contrast of the image
    change_contrast(image, 0.5);

    // Save the image to a file
    save_image(image, "output.ppm");

    // Free the memory allocated for the image
    free(image->data);
    free(image);

    return 0;
}