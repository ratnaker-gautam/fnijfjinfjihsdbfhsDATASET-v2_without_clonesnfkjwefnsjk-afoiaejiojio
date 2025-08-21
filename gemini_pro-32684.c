//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent an image
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Function to load an image from a file
Image *load_image(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 54, 1, file) != 1) {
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

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    unsigned char *data = malloc(width * height * 3);
    if (!data) {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(file);
        return NULL;
    }

    // Read the image data
    if (fread(data, width * height * 3, 1, file) != 1) {
        fprintf(stderr, "Error reading image data from file %s\n", filename);
        fclose(file);
        free(data);
        return NULL;
    }

    // Close the file
    fclose(file);

    // Create the image struct
    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error allocating memory for image struct\n");
        free(data);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->data = data;

    return image;
}

// Function to save an image to a file
int save_image(const Image *image, const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "wb");
    if (!file) {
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

    if (fwrite(header, 54, 1, file) != 1) {
        fprintf(stderr, "Error writing header to file %s\n", filename);
        fclose(file);
        return -1;
    }

    // Write the image data
    if (fwrite(image->data, image->width * image->height * 3, 1, file) != 1) {
        fprintf(stderr, "Error writing image data to file %s\n", filename);
        fclose(file);
        return -1;
    }

    // Close the file
    fclose(file);

    return 0;
}

// Function to flip an image horizontally
void flip_horizontal(Image *image) {
    // Iterate over each row
    for (int i = 0; i < image->height; i++) {
        // Iterate over each column
        for (int j = 0; j < image->width / 2; j++) {
            // Swap the pixels at (j, i) and (width - j - 1, i)
            unsigned char tmp = image->data[i * image->width + j];
            image->data[i * image->width + j] = image->data[i * image->width + image->width - j - 1];
            image->data[i * image->width + image->width - j - 1] = tmp;
        }
    }
}

// Function to flip an image vertically
void flip_vertical(Image *image) {
    // Iterate over each row
    for (int i = 0; i < image->height / 2; i++) {
        // Iterate over each column
        for (int j = 0; j < image->width; j++) {
            // Swap the pixels at (j, i) and (j, height - i - 1)
            unsigned char tmp = image->data[i * image->width + j];
            image->data[i * image->width + j] = image->data[(image->height - i - 1) * image->width + j];
            image->data[(image->height - i - 1) * image->width + j] = tmp;
        }
    }
}

// Function to change the brightness of an image
void change_brightness(Image *image, double factor) {
    // Iterate over each pixel
    for (int i = 0; i < image->width * image->height * 3; i++) {
        // Add the factor to the pixel value
        image->data[i] += factor;

        // Clamp the pixel value to the range [0, 255]
        if (image->data[i] < 0) {
            image->data[i] = 0;
        } else if (image->data[i] > 255) {
            image->data[i] = 255;
        }
    }
}

// Function to change the contrast of an image
void change_contrast(Image *image, double factor) {
    // Iterate over each pixel
    for (int i = 0; i < image->width * image->height * 3; i++) {
        // Multiply the pixel value by the factor
        image->data[i] *= factor;

        // Clamp the pixel value to the range [0, 255]
        if (image->data[i] < 0) {
            image->data[i] = 0;
        } else if (image->data[i] > 255) {
            image->data[i] = 255;
        }
    }
}

int main(int argc, char **argv) {
    // Check if the user has provided enough arguments
    if (argc < 3) {
        printf("Usage: %s <input_image> <output_image>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    // Flip the image horizontally
    flip_horizontal(image);

    // Flip the image vertically
    flip_vertical(image);

    // Change the brightness of the image
    change_brightness(image, 50);

    // Change the contrast of the image
    change_contrast(image, 1.5);

    // Save the output image
    save_image(image, argv[2]);

    // Free the image data
    free(image->data);
    free(image);

    return 0;
}