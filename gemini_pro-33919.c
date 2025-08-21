//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} pixel;

pixel pixels[WIDTH][HEIGHT];

void fill(int x, int y, pixel color) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }

    if (pixels[x][y].r == color.r && pixels[x][y].g == color.g && pixels[x][y].b == color.b) {
        return;
    }

    pixels[x][y] = color;

    fill(x - 1, y, color);
    fill(x + 1, y, color);
    fill(x, y - 1, color);
    fill(x, y + 1, color);
}

void draw_line(int x1, int y1, int x2, int y2, pixel color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x2 - x1) / dx;
    int sy = (y2 - y1) / dy;

    int err = dx - dy;

    while (true) {
        pixels[x1][y1] = color;

        if (x1 == x2 && y1 == y2) {
            break;
        }

        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }

        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_circle(int x, int y, int radius, pixel color) {
    int x0 = 0;
    int y0 = radius;
    int d = 3 - 2 * radius;

    while (y0 >= 0) {
        pixels[x + x0][y + y0] = color;
        pixels[x - x0][y + y0] = color;
        pixels[x + x0][y - y0] = color;
        pixels[x - x0][y - y0] = color;
        pixels[x + y0][y + x0] = color;
        pixels[x - y0][y + x0] = color;
        pixels[x + y0][y - x0] = color;
        pixels[x - y0][y - x0] = color;

        if (d < 0) {
            d += 4 * x0 + 6;
        } else {
            d += 4 * (x0 - y0) + 10;
            y0--;
        }

        x0++;
    }
}

void draw_rectangle(int x, int y, int width, int height, pixel color) {
    for (int i = 0; i < width; i++) {
        pixels[x + i][y] = color;
        pixels[x + i][y + height] = color;
    }

    for (int i = 0; i < height; i++) {
        pixels[x][y + i] = color;
        pixels[x + width][y + i] = color;
    }
}

void draw_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    fseek(fp, 10, SEEK_SET);

    int width, height;
    fread(&width, sizeof(int), 1, fp);
    fread(&height, sizeof(int), 1, fp);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char r, g, b;
            fread(&r, sizeof(unsigned char), 1, fp);
            fread(&g, sizeof(unsigned char), 1, fp);
            fread(&b, sizeof(unsigned char), 1, fp);

            pixels[x][y] = (pixel) {r, g, b};
        }
    }

    fclose(fp);
}

void save_image(const char *filename) {
    FILE *fp = fopen(filename, "wb");

    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    fwrite("BM", 2, 1, fp);

    int filesize = 14 + 40 + WIDTH * HEIGHT * 3;
    fwrite(&filesize, sizeof(int), 1, fp);

    int reserved = 0;
    fwrite(&reserved, sizeof(int), 1, fp);

    int offset = 14 + 40;
    fwrite(&offset, sizeof(int), 1, fp);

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

    int imagesize = WIDTH * HEIGHT * 3;
    fwrite(&imagesize, sizeof(int), 1, fp);

    int xresolution = 2835;
    fwrite(&xresolution, sizeof(int), 1, fp);

    int yresolution = 2835;
    fwrite(&yresolution, sizeof(int), 1, fp);

    int ncolors = 0;
    fwrite(&ncolors, sizeof(int), 1, fp);

    int importantcolors = 0;
    fwrite(&importantcolors, sizeof(int), 1, fp);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fwrite(&pixels[x][y].b, sizeof(unsigned char), 1, fp);
            fwrite(&pixels[x][y].g, sizeof(unsigned char), 1, fp);
            fwrite(&pixels[x][y].r, sizeof(unsigned char), 1, fp);
        }
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    draw_image(argv[1]);

    save_image("output.bmp");

    return 0;
}