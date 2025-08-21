//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define WIDTH 30
#define HEIGHT 10

typedef struct {
    unsigned char r, g, b;
} pixel_t;

void image_to_ascii(const char *filename, char *ascii_art) {
    FILE *image_file = fopen(filename, "rb");
    if (!image_file) {
        printf("Error: Unable to open image file.\n");
        exit(1);
    }

    pixel_t *pixels = (pixel_t *) malloc(WIDTH * HEIGHT * sizeof(pixel_t));
    if (!pixels) {
        printf("Error: Unable to allocate memory for pixels.\n");
        fclose(image_file);
        exit(1);
    }

    fread(pixels, WIDTH * HEIGHT * sizeof(pixel_t), 1, image_file);
    fclose(image_file);

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int index = y * WIDTH + x;
            char symbol = ' ';

            if (pixels[index].r > 128) symbol = '*';
            if (pixels[index].g > 128) symbol = (symbol == ' ') ? 'o' : symbol;
            if (pixels[index].b > 128) symbol = (symbol == ' ') ? '.' : symbol;

            ascii_art[y * (WIDTH + 1) + x] = symbol;
        }
    }

    free(pixels);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <image-file>\n", argv[0]);
        return 1;
    }

    char ascii_art[HEIGHT * (WIDTH + 1)];
    image_to_ascii(argv[1], ascii_art);

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            putchar(ascii_art[y * (WIDTH + 1) + x]);
        }
        putchar('\n');
    }

    return 0;
}