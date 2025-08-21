//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024
#define ASCII_CHARS " .:-=+*%@#"

// Structure to hold image data
typedef struct {
    int width;
    int height;
    unsigned char pixels[MAX_HEIGHT][MAX_WIDTH];
} Image;

// Function to load a PGM image
int load_pgm(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Couldn't open file %s\n", filename);
        return 0;
    }

    char format[3];
    fscanf(file, "%2s", format);

    // Check for PGM format
    if (strcmp(format, "P5") != 0) {
        fprintf(stderr, "Error: Unsupported file format.\n");
        fclose(file);
        return 0;
    }

    // Read image size and maximum pixel value
    fscanf(file, "%d %d", &img->width, &img->height);
    int max_val;
    fscanf(file, "%d", &max_val);
    fgetc(file); // Read the newline character after max value

    // Read pixel data
    fread(img->pixels, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
    return 1;
}

// Function to convert pixel value to ASCII character
char pixel_to_ascii(unsigned char pixel, int max_val) {
    int index = (pixel * (strlen(ASCII_CHARS) - 1)) / max_val;
    return ASCII_CHARS[index];
}

// Function to generate ASCII art from the image
void generate_ascii_art(const Image *img) {
    int i, j;
    for (i = 0; i < img->height; i++) {
        for (j = 0; j < img->width; j++) {
            char ascii_char = pixel_to_ascii(img->pixels[i][j], 255); // Assuming max_val is 255
            putchar(ascii_char);
        }
        putchar('\n'); // Move to the next line after each row
    }
}

// Main function to execute the program
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path_to_pgm_image>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Image img;
    if (!load_pgm(argv[1], &img)) {
        return EXIT_FAILURE;
    }

    printf("Generated ASCII Art:\n");
    generate_ascii_art(&img);

    return EXIT_SUCCESS;
}