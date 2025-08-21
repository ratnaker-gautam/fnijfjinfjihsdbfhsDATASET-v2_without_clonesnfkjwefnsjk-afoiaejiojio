//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_WIDTH 100
#define ASCII_HEIGHT 50
#define MAX_ASCII_CHAR 95 // 95 printable ASCII characters

// Greyscale intensity to ASCII characters
const char ASCII_CHARS[MAX_ASCII_CHAR] = "@%#*+=-:. "; // From dark to light

// Function to convert pixel intensity to corresponding ASCII character
char intensity_to_ascii(int intensity) {
    return ASCII_CHARS[(intensity * (MAX_ASCII_CHAR - 1)) / 255];
}

// Read a PGM image file and convert it to ASCII
void pgm_to_ascii(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return;
    }

    char header[3];
    int width, height, maxval;

    // Read the PGM header
    fgets(header, sizeof(header), file);
    if (strcmp(header, "P5\n") != 0) {
        fprintf(stderr, "Unsupported format, should be 'P5'\n");
        fclose(file);
        return;
    }

    fscanf(file, "%d %d", &width, &height);
    fscanf(file, "%d", &maxval);
    fgetc(file); // Consume the newline character

    if (height > ASCII_HEIGHT) {
        height = ASCII_HEIGHT; // Limit height for ASCII output
    }
    
    unsigned char *image_data = malloc(width * height * sizeof(unsigned char));
    fread(image_data, sizeof(unsigned char), width * height, file);
    fclose(file);

    // Prepare for ASCII conversion
    int aspect_ratio = height / ASCII_HEIGHT;
    
    // Print the ASCII art
    for (int y = 0; y < height; y += aspect_ratio) {
        for (int x = 0; x < width; x++) {
            int index = (y * width) + x;
            if (index < width * height) { // Avoid out of bounds
                char ascii_char = intensity_to_ascii(image_data[index]);
                putchar(ascii_char);
            }
        }
        putchar('\n');
    }

    free(image_data);
}

// Main function to handle input and call the conversion
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image.pgm>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pgm_to_ascii(argv[1]);

    return EXIT_SUCCESS;
}