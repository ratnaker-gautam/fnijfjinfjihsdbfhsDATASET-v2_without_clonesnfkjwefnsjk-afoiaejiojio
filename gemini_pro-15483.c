//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent an image
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Function to flip an image horizontally
void flip_horizontal(Image *image) {
    // Iterate over each row
    for (int y = 0; y < image->height; y++) {
        // Swap the pixels in each row
        for (int x = 0; x < image->width / 2; x++) {
            unsigned char temp = image->data[y * image->width + x];
            image->data[y * image->width + x] = image->data[y * image->width + image->width - 1 - x];
            image->data[y * image->width + image->width - 1 - x] = temp;
        }
    }
}

// Function to flip an image vertically
void flip_vertical(Image *image) {
    // Iterate over each column
    for (int x = 0; x < image->width; x++) {
        // Swap the pixels in each column
        for (int y = 0; y < image->height / 2; y++) {
            unsigned char temp = image->data[y * image->width + x];
            image->data[y * image->width + x] = image->data[(image->height - 1 - y) * image->width + x];
            image->data[(image->height - 1 - y) * image->width + x] = temp;
        }
    }
}

// Function to change the brightness of an image
void change_brightness(Image *image, int brightness) {
    // Iterate over each pixel
    for (int i = 0; i < image->width * image->height; i++) {
        // Clamp the brightness to the range [0, 255]
        int new_brightness = fmax(0, fmin(255, image->data[i] + brightness));
        image->data[i] = new_brightness;
    }
}

// Function to change the contrast of an image
void change_contrast(Image *image, int contrast) {
    // Iterate over each pixel
    for (int i = 0; i < image->width * image->height; i++) {
        // Calculate the new contrast
        int new_contrast = round((image->data[i] - 127.5) * (1 + contrast / 100.0) + 127.5);
        // Clamp the contrast to the range [0, 255]
        image->data[i] = fmax(0, fmin(255, new_contrast));
    }
}

// Function to load an image from a file
Image *load_image(const char *filename) {
    // Open the file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        fprintf(stderr, "Error reading header from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file %s is not a valid BMP file\n", filename);
        fclose(fp);
        return NULL;
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    unsigned char *data = malloc(width * height * 3);
    if (data == NULL) {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(data, 1, width * height * 3, fp) != width * height * 3) {
        fprintf(stderr, "Error reading image data from file %s\n", filename);
        fclose(fp);
        free(data);
        return NULL;
    }

    // Close the file
    fclose(fp);

    // Create the image struct
    Image *image = malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    image->data = data;

    return image;
}

// Function to save an image to a file
int save_image(const char *filename, Image *image) {
    // Open the file
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return -1;
    }

    // Write the header
    unsigned char header[54];
    header[0] = 'B';
    header[1] = 'M';
    *(int *)&header[2] = 54 + image->width * image->height * 3;
    *(int *)&header[10] = 54;
    *(int *)&header[14] = 40;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    *(short *)&header[26] = 1;
    *(short *)&header[28] = 24;
    *(int *)&header[30] = 0;
    *(int *)&header[34] = 0;
    *(int *)&header[38] = 0;
    *(int *)&header[42] = 0;
    *(int *)&header[46] = 0;
    *(int *)&header[50] = 0;
    if (fwrite(header, 1, 54, fp) != 54) {
        fprintf(stderr, "Error writing header to file %s\n", filename);
        fclose(fp);
        return -1;
    }

    // Write the image data
    if (fwrite(image->data, 1, image->width * image->height * 3, fp) != image->width * image->height * 3) {
        fprintf(stderr, "Error writing image data to file %s\n", filename);
        fclose(fp);
        return -1;
    }

    // Close the file
    fclose(fp);

    return 0;
}

// Function to free the memory allocated for an image
void free_image(Image *image) {
    if (image != NULL) {
        if (image->data != NULL) {
            free(image->data);
        }
        free(image);
    }
}

// Main function
int main(int argc, char **argv) {
    // Check the number of arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_image> <output_image>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (image == NULL) {
        fprintf(stderr, "Error loading image %s\n", argv[1]);
        return 1;
    }

    // Flip the image horizontally
    flip_horizontal(image);

    // Flip the image vertically
    flip_vertical(image);

    // Change the brightness of the image
    change_brightness(image, 50);

    // Change the contrast of the image
    change_contrast(image, 20);

    // Save the output image
    if (save_image(argv[2], image) != 0) {
        fprintf(stderr, "Error saving image %s\n", argv[2]);
        free_image(image);
        return 1;
    }

    // Free the memory allocated for the image
    free_image(image);

    return 0;
}