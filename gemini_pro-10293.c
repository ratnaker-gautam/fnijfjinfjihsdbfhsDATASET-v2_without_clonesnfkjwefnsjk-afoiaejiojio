//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    char r, g, b;
} Color;

typedef struct {
    Color pixels[WIDTH][HEIGHT];
} Image;

void create_image(Image *image) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            image->pixels[x][y].r = rand() % 256;
            image->pixels[x][y].g = rand() % 256;
            image->pixels[x][y].b = rand() % 256;
        }
    }
}

void save_image(Image *image, char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            fwrite(&image->pixels[x][y], sizeof(Color), 1, file);
        }
    }

    fclose(file);
}

int main() {
    Image image;

    create_image(&image);
    save_image(&image, "image.ppm");

    return 0;
}