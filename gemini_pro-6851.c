//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the ASCII characters used for the conversion
#define ASCII_CHARS " .:-=+*#%@"

// Function to convert an image to ASCII art
void image_to_ascii(char *filename) {
    // Open the image file
    FILE *image = fopen(filename, "rb");
    if (image == NULL) {
        perror("Error opening image file");
        exit(1);
    }

    // Get the image dimensions
    int width, height;
    fread(&width, sizeof(int), 1, image);
    fread(&height, sizeof(int), 1, image);

    // Allocate memory for the image data
    unsigned char *data = malloc(width * height * 3);
    if (data == NULL) {
        perror("Error allocating memory for image data");
        exit(1);
    }

    // Read the image data
    fread(data, 1, width * height * 3, image);

    // Convert the image data to ASCII art
    char *ascii_art = malloc(width * height + 1);
    if (ascii_art == NULL) {
        perror("Error allocating memory for ASCII art");
        exit(1);
    }
    ascii_art[0] = '\0';

    for (int i = 0; i < width * height; i++) {
        // Calculate the average pixel value
        int avg = (data[i * 3] + data[i * 3 + 1] + data[i * 3 + 2]) / 3;

        // Convert the average pixel value to an ASCII character
        char ascii_char = ASCII_CHARS[avg / (256 / strlen(ASCII_CHARS))];

        // Append the ASCII character to the ASCII art string
        strcat(ascii_art, &ascii_char);
    }

    // Print the ASCII art
    printf("%s", ascii_art);

    // Free the allocated memory
    free(data);
    free(ascii_art);
    fclose(image);
}

// Main function
int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <image file>\n", argv[0]);
        exit(1);
    }

    // Convert the image to ASCII art
    image_to_ascii(argv[1]);

    return 0;
}