//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 60

// Function to convert image to ASCII art
void image_to_ascii(char *filename, char *output_filename) {
    FILE *input_file, *output_file;
    int x, y, i, j, num_pixels = 0, pixel_value;
    char pixel_char, line[WIDTH + 1];

    // Open input and output files
    input_file = fopen(filename, "rb");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }
    output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        exit(1);
    }

    // Read header of input file
    fseek(input_file, 0, SEEK_SET);
    fread(&num_pixels, sizeof(int), 1, input_file);

    // Convert each pixel to ASCII character
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            fread(&pixel_value, sizeof(char), 1, input_file);
            pixel_char = (pixel_value / 16) % 6 + '0';
            line[x] = pixel_char;
        }
        fwrite(line, sizeof(char), WIDTH + 1, output_file);
    }

    // Close files
    fclose(input_file);
    fclose(output_file);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }

    image_to_ascii(argv[1], argv[2]);

    printf("ASCII art generated successfully!\n");
    return 0;
}