//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 640
#define HEIGHT 480

typedef struct {
    unsigned char r, g, b, a;
} Pixel;

Pixel pixels[WIDTH * HEIGHT];

void generate_art() {
    int x, y, i, j;
    float r, g, b;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            i = x * WIDTH + y;

            r = (float)x / WIDTH;
            g = (float)y / HEIGHT;
            b = (float)(x + y) / (WIDTH + HEIGHT);

            pixels[i].r = (unsigned char)(r * 255);
            pixels[i].g = (unsigned char)(g * 255);
            pixels[i].b = (unsigned char)(b * 255);
            pixels[i].a = 255;
        }
    }
}

void write_ppm(FILE *fp) {
    int x, y;

    fprintf(fp, "P3\n");
    fprintf(fp, "%d %d\n", WIDTH, HEIGHT);
    fprintf(fp, "255\n");

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            fprintf(fp, "%d %d %d ", pixels[x * WIDTH + y].r, pixels[x * WIDTH + y].g, pixels[x * WIDTH + y].b);
        }
    }
}

int main() {
    FILE *fp;

    generate_art();

    fp = fopen("art.ppm", "w");
    write_ppm(fp);
    fclose(fp);

    return 0;
}