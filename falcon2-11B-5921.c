//Falcon2-11B DATASET v1.0 Category: Image to ASCII art converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x;
    int y;
    char symbol;
} Pixel;

void convert_to_ascii(const char *image_filename, char *ascii_art_filename) {
    FILE *image_file = fopen(image_filename, "rb");
    if (image_file == NULL) {
        printf("Error opening image file.\n");
        exit(1);
    }

    FILE *ascii_file = fopen(ascii_art_filename, "w");
    if (ascii_file == NULL) {
        printf("Error creating ASCII art file.\n");
        fclose(image_file);
        exit(1);
    }

    Pixel pixels[HEIGHT][WIDTH];
    int num_pixels = 0;

    int row = 0;
    while (fread(pixels[row], sizeof(Pixel), HEIGHT, image_file) == HEIGHT) {
        int col = 0;
        while (col < WIDTH) {
            if (pixels[row][col].symbol!= 0) {
                fwrite(&pixels[row][col], sizeof(Pixel), 1, ascii_file);
            }
            col++;
        }
        row++;
    }
    fclose(image_file);
    fclose(ascii_file);
}

int main() {
    char ascii_art_filename[100];
    printf("Enter the name of the ASCII art file to create: ");
    fgets(ascii_art_filename, sizeof(ascii_art_filename), stdin);
    ascii_art_filename[strcspn(ascii_art_filename, "\n")] = '\0';

    convert_to_ascii("image.png", ascii_art_filename);

    return 0;
}