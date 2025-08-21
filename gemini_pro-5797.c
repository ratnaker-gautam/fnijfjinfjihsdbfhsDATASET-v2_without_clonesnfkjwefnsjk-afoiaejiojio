//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum image dimensions
#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

// Image data structure
typedef struct {
    int width;
    int height;
    unsigned char *pixels;
} Image;

// Load an image from a file
Image *load_image(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[18];
    if (fread(header, sizeof(header), 1, file) != 1) {
        fprintf(stderr, "Error reading header from file: %s\n", filename);
        fclose(file);
        return NULL;
    }

    // Check the header
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: File is not a valid BMP file: %s\n", filename);
        fclose(file);
        return NULL;
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error allocating memory for image: %s\n", filename);
        fclose(file);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->pixels = malloc(width * height * 3);
    if (!image->pixels) {
        fprintf(stderr, "Error allocating memory for image pixels: %s\n", filename);
        free(image);
        fclose(file);
        return NULL;
    }

    // Read the image data
    if (fread(image->pixels, width * height * 3, 1, file) != 1) {
        fprintf(stderr, "Error reading image data from file: %s\n", filename);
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
int save_image(const char *filename, Image *image) {
    // Open the file
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return -1;
    }

    // Write the header
    unsigned char header[18] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0,
        54, 0, 0, 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    };

    *(int *)&header[2] = sizeof(header) + image->width * image->height * 3;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;

    if (fwrite(header, sizeof(header), 1, file) != 1) {
        fprintf(stderr, "Error writing header to file: %s\n", filename);
        fclose(file);
        return -1;
    }

    // Write the image data
    if (fwrite(image->pixels, image->width * image->height * 3, 1, file) != 1) {
        fprintf(stderr, "Error writing image data to file: %s\n", filename);
        fclose(file);
        return -1;
    }

    // Close the file
    fclose(file);

    // Return 0 if successful
    return 0;
}

// Invert the colors of an image
void invert_colors(Image *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        image->pixels[i * 3] = 255 - image->pixels[i * 3];
        image->pixels[i * 3 + 1] = 255 - image->pixels[i * 3 + 1];
        image->pixels[i * 3 + 2] = 255 - image->pixels[i * 3 + 2];
    }
}

// Apply a sepia filter to an image
void sepia_filter(Image *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        unsigned char r = image->pixels[i * 3];
        unsigned char g = image->pixels[i * 3 + 1];
        unsigned char b = image->pixels[i * 3 + 2];

        image->pixels[i * 3] = (r * 0.393 + g * 0.769 + b * 0.189);
        image->pixels[i * 3 + 1] = (r * 0.349 + g * 0.686 + b * 0.168);
        image->pixels[i * 3 + 2] = (r * 0.272 + g * 0.534 + b * 0.131);
    }
}

// Emboss an image
void emboss(Image *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        unsigned char r = image->pixels[i * 3];
        unsigned char g = image->pixels[i * 3 + 1];
        unsigned char b = image->pixels[i * 3 + 2];

        // Calculate the gradient in the x and y directions
        int dx = (i % image->width == image->width - 1) ? 0 : image->pixels[(i + 1) * 3] - r;
        int dy = (i / image->width == image->height - 1) ? 0 : image->pixels[(i + image->width) * 3] - r;

        // Calculate the new pixel value
        unsigned char new_r = r + (128 * dx) / 255;
        unsigned char new_g = g + (128 * dy) / 255;
        unsigned char new_b = b + (128 * (dx + dy)) / 255;

        // Clamp the new pixel value to 0-255
        new_r = (new_r > 255) ? 255 : new_r;
        new_g = (new_g > 255) ? 255 : new_g;
        new_b = (new_b > 255) ? 255 : new_b;

        // Set the new pixel value
        image->pixels[i * 3] = new_r;
        image->pixels[i * 3 + 1] = new_g;
        image->pixels[i * 3 + 2] = new_b;
    }
}

// Main function
int main(int argc, char **argv) {
    // Check the arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (!image) {
        fprintf(stderr, "Error loading image: %s\n", argv[1]);
        return 1;
    }

    // Apply the filter
    invert_colors(image);
    // sepia_filter(image);
    // emboss(image);

    // Save the output image
    if (save_image(argv[2], image) != 0) {
        fprintf(stderr, "Error saving image: %s\n", argv[2]);
        return 1;
    }

    // Free the image
    free(image->pixels);
    free(image);

    return 0;
}