//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Image struct
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// ASCII character set
static const char *ascii_chars = " .:-=+*#%@";

// Convert image to ASCII art
char *image_to_ascii(Image *image) {
    // Allocate memory for the ASCII art
    char *ascii_art = malloc(image->width * image->height + 1);

    // Iterate over each pixel in the image
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            // Get the pixel value
            unsigned char pixel_value = image->data[y * image->width + x];

            // Convert the pixel value to an ASCII character
            int ascii_index = (int) round(((double) pixel_value / 255) * (strlen(ascii_chars) - 1));
            ascii_art[y * image->width + x] = ascii_chars[ascii_index];
        }
    }

    // Add a newline character to the end of the ASCII art
    ascii_art[image->width * image->height] = '\0';

    // Return the ASCII art
    return ascii_art;
}

// Load image from file
Image *load_image(const char *filename) {
    // Open the image file
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    // Read the image header
    unsigned char header[54];
    if (fread(header, 1, 54, file) != 54) {
        fprintf(stderr, "Error: could not read image header\n");
        fclose(file);
        return NULL;
    }

    // Check if the file is a valid BMP image
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file is not a valid BMP image\n");
        fclose(file);
        return NULL;
    }

    // Get the image width and height
    int width = *(int *) &header[18];
    int height = *(int *) &header[22];

    // Allocate memory for the image data
    unsigned char *data = malloc(width * height);

    // Read the image data
    if (fread(data, 1, width * height, file) != width * height) {
        fprintf(stderr, "Error: could not read image data\n");
        fclose(file);
        free(data);
        return NULL;
    }

    // Close the image file
    fclose(file);

    // Create the image struct
    Image *image = malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    image->data = data;

    // Return the image
    return image;
}

// Free the image
void free_image(Image *image) {
    // Free the image data
    free(image->data);

    // Free the image struct
    free(image);
}

// Print the ASCII art
void print_ascii_art(char *ascii_art, int width, int height) {
    // Print the ASCII art to the console
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf("%c", ascii_art[y * width + x]);
        }
        printf("\n");
    }
}

// Main function
int main(int argc, char **argv) {
    // Check if the user has specified an image file
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    // Load the image from the file
    Image *image = load_image(argv[1]);
    if (image == NULL) {
        return 1;
    }

    // Convert the image to ASCII art
    char *ascii_art = image_to_ascii(image);

    // Print the ASCII art
    print_ascii_art(ascii_art, image->width, image->height);

    // Free the image and the ASCII art
    free_image(image);
    free(ascii_art);

    return 0;
}