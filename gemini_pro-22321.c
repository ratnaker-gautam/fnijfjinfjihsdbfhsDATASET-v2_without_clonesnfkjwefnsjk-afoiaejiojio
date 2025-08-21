//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct Pixel {
    unsigned char r, g, b;
} Pixel;

Pixel pixels[WIDTH * HEIGHT];

void generate_pixel_art() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = y * WIDTH + x;
            pixels[index].r = (x + y) % 256;
            pixels[index].g = (x - y) % 256;
            pixels[index].b = (x * y) % 256;
        }
    }
}

void save_bitmap(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }

    // Write the bitmap header
    fprintf(fp, "BM");
    int filesize = sizeof(pixels) + 54;
    fwrite(&filesize, sizeof(int), 1, fp);
    int reserved = 0;
    fwrite(&reserved, sizeof(int), 1, fp);
    int offset = 54;
    fwrite(&offset, sizeof(int), 1, fp);

    // Write the DIB header
    int headersize = 40;
    fwrite(&headersize, sizeof(int), 1, fp);
    int width = WIDTH;
    fwrite(&width, sizeof(int), 1, fp);
    int height = HEIGHT;
    fwrite(&height, sizeof(int), 1, fp);
    int planes = 1;
    fwrite(&planes, sizeof(short), 1, fp);
    int bitsperpixel = 24;
    fwrite(&bitsperpixel, sizeof(short), 1, fp);
    int compression = 0;
    fwrite(&compression, sizeof(int), 1, fp);
    int imagesize = sizeof(pixels);
    fwrite(&imagesize, sizeof(int), 1, fp);
    int hres = 0;
    fwrite(&hres, sizeof(int), 1, fp);
    int vres = 0;
    fwrite(&vres, sizeof(int), 1, fp);
    int colors = 0;
    fwrite(&colors, sizeof(int), 1, fp);
    int importantcolors = 0;
    fwrite(&importantcolors, sizeof(int), 1, fp);

    // Write the pixel data
    fwrite(pixels, sizeof(Pixel), WIDTH * HEIGHT, fp);

    fclose(fp);
}

int main() {
    generate_pixel_art();
    save_bitmap("pixel_art.bmp");
    return 0;
}