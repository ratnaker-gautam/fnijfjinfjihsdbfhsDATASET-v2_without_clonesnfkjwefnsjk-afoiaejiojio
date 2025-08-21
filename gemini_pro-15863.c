//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the ASCII character set
#define ASCII_SET " .,-~:;!@#$%^&*()_+`ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz1234567890"

// Get the luminance of a pixel
double get_luminance(unsigned char r, unsigned char g, unsigned char b) {
    return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

// Convert a luminance value to an ASCII character
char get_ascii_char(double luminance) {
    int index = (int)(luminance * (strlen(ASCII_SET) - 1));
    return ASCII_SET[index];
}

// Convert an image to ASCII art
char *image_to_ascii(unsigned char *image_data, int width, int height) {
    // Allocate memory for the ASCII art
    char *ascii_art = malloc(width * height + 1);
    if (ascii_art == NULL) {
        return NULL;
    }

    // Loop through each pixel in the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Get the RGB values of the pixel
            unsigned char r = image_data[y * width * 3 + x * 3];
            unsigned char g = image_data[y * width * 3 + x * 3 + 1];
            unsigned char b = image_data[y * width * 3 + x * 3 + 2];

            // Get the luminance of the pixel
            double luminance = get_luminance(r, g, b);

            // Convert the luminance to an ASCII character
            char ascii_char = get_ascii_char(luminance);

            // Append the ASCII character to the ASCII art
            ascii_art[y * width + x] = ascii_char;
        }
    }

    // Terminate the ASCII art with a null character
    ascii_art[width * height] = '\0';

    // Return the ASCII art
    return ascii_art;
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user provided an image file
    if (argc < 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    // Open the image file
    FILE *image_file = fopen(argv[1], "rb");
    if (image_file == NULL) {
        printf("Error opening image file: %s\n", argv[1]);
        return 1;
    }

    // Get the image dimensions
    int width, height;
    fscanf(image_file, "%d %d", &width, &height);

    // Allocate memory for the image data
    unsigned char *image_data = malloc(width * height * 3);
    if (image_data == NULL) {
        printf("Error allocating memory for image data\n");
        fclose(image_file);
        return 1;
    }

    // Read the image data from the file
    fread(image_data, width * height * 3, 1, image_file);

    // Close the image file
    fclose(image_file);

    // Convert the image to ASCII art
    char *ascii_art = image_to_ascii(image_data, width, height);

    if (ascii_art == NULL) {
        printf("Error converting image to ASCII art\n");
        free(image_data);
        return 1;
    }

    // Print the ASCII art to the console
    printf("%s", ascii_art);

    // Free the memory allocated for the ASCII art and the image data
    free(ascii_art);
    free(image_data);

    return 0;
}