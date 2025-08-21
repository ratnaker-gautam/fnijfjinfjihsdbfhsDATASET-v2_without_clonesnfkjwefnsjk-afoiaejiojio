//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 25

// Function to print ASCII art
void print_ascii_art(char *ascii_art) {
    int i = 0;
    while (ascii_art[i]!= '\0') {
        printf("%c", ascii_art[i]);
        i++;
    }
}

int main() {
    // Open input image file
    FILE *input_file = fopen("romeo_and_juliet.jpg", "rb");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read input image data
    unsigned char input_data[WIDTH * HEIGHT];
    fread(input_data, sizeof(unsigned char), WIDTH * HEIGHT, input_file);
    fclose(input_file);

    // Convert input image data to ASCII art
    char ascii_art[WIDTH * HEIGHT];
    int ascii_art_index = 0;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int pixel_value = input_data[(y * WIDTH) + x];
            if (pixel_value < 128) {
                ascii_art[ascii_art_index] = '@';
            } else if (pixel_value < 192) {
                ascii_art[ascii_art_index] = '#';
            } else if (pixel_value < 224) {
                ascii_art[ascii_art_index] = '$';
            } else {
                ascii_art[ascii_art_index] = '%';
            }
            ascii_art_index++;
        }
    }

    // Print ASCII art
    print_ascii_art(ascii_art);

    return 0;
}