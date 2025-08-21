//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the image
#define MAX_SIZE 1024

// Define the RGB color components
typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} RGB;

// Define the image structure
typedef struct {
    int width;
    int height;
    RGB *pixels;
} Image;

// Load an image from a file
Image *load_image(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 1, 54, file) != 54) {
        fprintf(stderr, "Error reading header from file: %s\n", filename);
        fclose(file);
        return NULL;
    }

    // Check the header
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file is not a BMP file\n");
        fclose(file);
        return NULL;
    }

    // Get the image dimensions
    int width = *((int *)&header[18]);
    int height = *((int *)&header[22]);

    // Check the image dimensions
    if (width <= 0 || height <= 0) {
        fprintf(stderr, "Error: invalid image dimensions\n");
        fclose(file);
        return NULL;
    }

    // Allocate memory for the image
    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        fprintf(stderr, "Error allocating memory for image\n");
        fclose(file);
        return NULL;
    }

    // Set the image dimensions
    image->width = width;
    image->height = height;

    // Allocate memory for the pixels
    image->pixels = malloc(sizeof(RGB) * width * height);
    if (image->pixels == NULL) {
        fprintf(stderr, "Error allocating memory for pixels\n");
        free(image);
        fclose(file);
        return NULL;
    }

    // Read the pixels
    if (fread(image->pixels, sizeof(RGB), width * height, file) != width * height) {
        fprintf(stderr, "Error reading pixels from file: %s\n", filename);
        free(image->pixels);
        free(image);
        fclose(file);
        return NULL;
    }

    // Close the file
    fclose(file);

    // Return the image
    return image;
}

// Save an image to a file
void save_image(const Image *image, const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    // Write the header
    unsigned char header[54] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    };
    *((int *)&header[18]) = image->width;
    *((int *)&header[22]) = image->height;
    if (fwrite(header, 1, 54, file) != 54) {
        fprintf(stderr, "Error writing header to file: %s\n", filename);
        fclose(file);
        return;
    }

    // Write the pixels
    if (fwrite(image->pixels, sizeof(RGB), image->width * image->height, file) != image->width * image->height) {
        fprintf(stderr, "Error writing pixels to file: %s\n", filename);
        fclose(file);
        return;
    }

    // Close the file
    fclose(file);
}

// Invert the colors of an image
void invert_image(Image *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        image->pixels[i].red = 255 - image->pixels[i].red;
        image->pixels[i].green = 255 - image->pixels[i].green;
        image->pixels[i].blue = 255 - image->pixels[i].blue;
    }
}

// Convert an image to grayscale
void grayscale_image(Image *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        unsigned char gray = (image->pixels[i].red + image->pixels[i].green + image->pixels[i].blue) / 3;
        image->pixels[i].red = gray;
        image->pixels[i].green = gray;
        image->pixels[i].blue = gray;
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image> <output image>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (image == NULL) {
        return 1;
    }

    // Invert the colors of the image
    invert_image(image);

    // Convert the image to grayscale
    grayscale_image(image);

    // Save the output image
    save_image(image, argv[2]);

    // Free the image
    free(image->pixels);
    free(image);

    return 0;
}