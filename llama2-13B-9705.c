//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480
#define BITS_PER_PIXEL 32
#define MAX_COLORS 256

typedef struct {
    int x;
    int y;
    int color;
} Pixel;

typedef struct {
    int width;
    int height;
    Pixel pixels[WIDTH * HEIGHT];
} Image;

void init_image(Image *image) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image->pixels[i].color = rand() % MAX_COLORS;
    }
}

void draw_line(Image *image, int x1, int y1, int x2, int y2) {
    for (int i = x1; i <= x2; i++) {
        image->pixels[i + y1 * WIDTH].color = image->pixels[i + y2 * WIDTH].color;
    }
}

void draw_rectangle(Image *image, int x, int y, int width, int height) {
    for (int i = x; i <= x + width; i++) {
        for (int j = y; j <= y + height; j++) {
            image->pixels[i + j * WIDTH].color = image->pixels[i + j * WIDTH].color;
        }
    }
}

void draw_ellipse(Image *image, int x, int y, int width, int height) {
    int dx = width / 2;
    int dy = height / 2;
    int err = width / 2;
    int ox = x + dx;
    int oy = y + dy;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            image->pixels[ox + j * WIDTH].color = image->pixels[ox + j * WIDTH].color;
        }
        ox += dx;
        err -= dy;
        if (err < 0) {
            ox -= dx;
            err += dy;
        }
    }
}

void draw_arc(Image *image, int x, int y, int width, int height, int start, int end) {
    int dx = width / 2;
    int dy = height / 2;
    int err = width / 2;
    int ox = x + dx;
    int oy = y + dy;

    for (int i = start; i <= end; i++) {
        image->pixels[ox + i * WIDTH].color = image->pixels[ox + i * WIDTH].color;
    }
}

void clear_image(Image *image) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image->pixels[i].color = 0;
    }
}

void save_image(Image *image, char *filename) {
    FILE *file = fopen(filename, "wb");
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        fwrite(&image->pixels[i].color, sizeof(int), 1, file);
    }
    fclose(file);
}

int main() {
    Image image;
    init_image(&image);

    draw_line(&image, 0, 0, WIDTH, HEIGHT);
    draw_rectangle(&image, 100, 100, 200, 100);
    draw_ellipse(&image, 200, 200, 100, 50);
    draw_arc(&image, 300, 300, 50, 50, 0, 360);

    clear_image(&image);
    save_image(&image, "image.bmp");

    return 0;
}