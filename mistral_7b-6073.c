//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 32
#define BPP 3
#define MAX_COLOR 16

typedef struct {
    unsigned char r, g, b;
} color_t;

typedef struct {
    int x, y;
    color_t pix;
} pixel_t;

void generate_random_color(color_t *c) {
    for (int i = 0; i < BPP; ++i)
        c->r = rand() % 256;
}

void init_pixel_array(pixel_t *pixels) {
    for (int i = 0; i < WIDTH * HEIGHT; ++i) {
        pixels[i].x = i % WIDTH;
        pixels[i].y = i / WIDTH;
        generate_random_color(&(pixels[i].pix));
    }
}

void print_pixel_array(pixel_t *pixels) {
    FILE *file = fopen("output.ppm", "w");

    fprintf(file, "P3\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR);

    for (int i = 0; i < WIDTH * HEIGHT; ++i) {
        fprintf(file, "%d %d %d ", pixels[i].pix.r, pixels[i].pix.g, pixels[i].pix.b);
        if ((i + 1) % WIDTH == 0)
            fprintf(file, "\n");
    }

    fclose(file);
}

int main() {
    srand(time(NULL));

    pixel_t pixels[WIDTH * HEIGHT];

    init_pixel_array(pixels);
    print_pixel_array(pixels);

    printf("Wow! You've just generated a unique pixel art in a surprised style.\n");

    return EXIT_SUCCESS;
}