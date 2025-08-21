//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 64
#define HEIGHT 64
#define MAX_COLOR 255

typedef struct {
    unsigned char r, g, b;
} Color;

typedef struct {
    Color pixels[WIDTH][HEIGHT];
} Image;

void init_image(Image *image) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image->pixels[i][j].r = 0;
            image->pixels[i][j].g = 0;
            image->pixels[i][j].b = 0;
        }
    }
}

void set_pixel(Image *image, int x, int y, Color color) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }

    image->pixels[x][y] = color;
}

void draw_line(Image *image, int x1, int y1, int x2, int y2, Color color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int err = (dx > dy ? dx : -dy) / 2;

    while (x1 != x2 || y1 != y2) {
        set_pixel(image, x1, y1, color);
        int e2 = err;
        if (e2 > -dx) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dy) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_circle(Image *image, int x0, int y0, int radius, Color color) {
    int x = radius;
    int y = 0;
    int err = 0;

    while (x >= y) {
        set_pixel(image, x0 + x, y0 + y, color);
        set_pixel(image, x0 + y, y0 + x, color);
        set_pixel(image, x0 - y, y0 + x, color);
        set_pixel(image, x0 - x, y0 + y, color);
        set_pixel(image, x0 - x, y0 - y, color);
        set_pixel(image, x0 - y, y0 - x, color);
        set_pixel(image, x0 + y, y0 - x, color);
        set_pixel(image, x0 + x, y0 - y, color);

        if (err <= 0) {
            y++;
            err += 2 * y + 1;
        }
        if (err > 0) {
            x--;
            err -= 2 * x + 1;
        }
    }
}

void draw_rectangle(Image *image, int x1, int y1, int x2, int y2, Color color) {
    for (int i = x1; i <= x2; i++) {
        set_pixel(image, i, y1, color);
        set_pixel(image, i, y2, color);
    }
    for (int i = y1; i <= y2; i++) {
        set_pixel(image, x1, i, color);
        set_pixel(image, x2, i, color);
    }
}

void save_image(Image *image, char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        return;
    }

    fprintf(file, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fwrite(&image->pixels[i][j], sizeof(Color), 1, file);
        }
    }

    fclose(file);
}

int main() {
    Image image;
    init_image(&image);

    Color red = {MAX_COLOR, 0, 0};
    Color green = {0, MAX_COLOR, 0};
    Color blue = {0, 0, MAX_COLOR};
    Color white = {MAX_COLOR, MAX_COLOR, MAX_COLOR};
    Color black = {0, 0, 0};

    draw_line(&image, 0, 0, WIDTH - 1, HEIGHT - 1, red);
    draw_line(&image, 0, HEIGHT - 1, WIDTH - 1, 0, green);
    draw_circle(&image, WIDTH / 2, HEIGHT / 2, 10, blue);
    draw_rectangle(&image, 10, 10, 50, 50, white);

    save_image(&image, "pixel_art.ppm");

    return 0;
}