//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 200
#define HEIGHT 200
#define MAX_COLOR 256

typedef struct {
    int x;
    int y;
    int color;
} Pixel;

void generate_pixels(Pixel *pixels, int num_pixels);
void draw_pixels(Pixel *pixels, int num_pixels);
void save_to_file(Pixel *pixels, int num_pixels, char *filename);

int main() {
    srand(time(NULL));
    Pixel pixels[WIDTH * HEIGHT];
    generate_pixels(pixels, WIDTH * HEIGHT);
    draw_pixels(pixels, WIDTH * HEIGHT);
    save_to_file(pixels, WIDTH * HEIGHT, "image.bmp");
    return 0;
}

void generate_pixels(Pixel *pixels, int num_pixels) {
    for (int i = 0; i < num_pixels; i++) {
        pixels[i].x = rand() % WIDTH;
        pixels[i].y = rand() % HEIGHT;
        pixels[i].color = rand() % MAX_COLOR;
    }
}

void draw_pixels(Pixel *pixels, int num_pixels) {
    FILE *fp = fopen("image.bmp", "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    fwrite(&num_pixels, sizeof(int), 1, fp);
    fwrite(pixels, sizeof(Pixel), num_pixels, fp);

    fclose(fp);
}

void save_to_file(Pixel *pixels, int num_pixels, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    fwrite(&num_pixels, sizeof(int), 1, fp);
    fwrite(pixels, sizeof(Pixel), num_pixels, fp);

    fclose(fp);
}