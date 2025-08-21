//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 50

unsigned char image[WIDTH * HEIGHT];

void load_image(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }

    fread(image, WIDTH * HEIGHT, 1, file);
    fclose(file);
}

void convert_to_ascii() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        double brightness = image[i] / 255.0;
        char c;

        if (brightness <= 0.1) {
            c = ' ';
        } else if (brightness <= 0.2) {
            c = '.';
        } else if (brightness <= 0.3) {
            c = ',';
        } else if (brightness <= 0.4) {
            c = ':';
        } else if (brightness <= 0.5) {
            c = ';';
        } else if (brightness <= 0.6) {
            c = '!';
        } else if (brightness <= 0.7) {
            c = '?';
        } else if (brightness <= 0.8) {
            c = '*';
        } else if (brightness <= 0.9) {
            c = '#';
        } else {
            c = '@';
        }

        printf("%c", c);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    load_image(argv[1]);
    convert_to_ascii();

    return 0;
}