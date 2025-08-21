//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    unsigned char r, g, b;
} pixel;

typedef struct {
    pixel pixels[WIDTH][HEIGHT];
} image;

void init_image(image *img) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            img->pixels[i][j].r = 0;
            img->pixels[i][j].g = 0;
            img->pixels[i][j].b = 0;
        }
    }
}

void set_pixel(image *img, int x, int y, pixel color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        img->pixels[x][y] = color;
    }
}

void draw_line(image *img, int x1, int y1, int x2, int y2, pixel color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int err = dx - dy;

    while (x1 != x2 || y1 != y2) {
        set_pixel(img, x1, y1, color);
        int e2 = err * 2;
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

void draw_circle(image *img, int x, int y, int radius, pixel color) {
    int x1 = 0, y1 = radius;
    int err = 1 - radius;

    while (x1 <= y1) {
        set_pixel(img, x + x1, y + y1, color);
        set_pixel(img, x - x1, y + y1, color);
        set_pixel(img, x + x1, y - y1, color);
        set_pixel(img, x - x1, y - y1, color);
        set_pixel(img, x + y1, y + x1, color);
        set_pixel(img, x - y1, y + x1, color);
        set_pixel(img, x + y1, y - x1, color);
        set_pixel(img, x - y1, y - x1, color);

        x1++;

        if (err < 0) {
            err += 2 * x1 + 1;
        } else {
            y1--;
            err += 2 * (x1 - y1 + 1);
        }
    }
}

void draw_rectangle(image *img, int x1, int y1, int x2, int y2, pixel color) {
    for (int i = x1; i <= x2; i++) {
        set_pixel(img, i, y1, color);
        set_pixel(img, i, y2, color);
    }
    for (int j = y1; j <= y2; j++) {
        set_pixel(img, x1, j, color);
        set_pixel(img, x2, j, color);
    }
}

void draw_triangle(image *img, int x1, int y1, int x2, int y2, int x3, int y3, pixel color) {
    draw_line(img, x1, y1, x2, y2, color);
    draw_line(img, x2, y2, x3, y3, color);
    draw_line(img, x3, y3, x1, y1, color);
}

void write_image(image *img, char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return;
    }
    fprintf(file, "P3\n");
    fprintf(file, "%d %d\n", WIDTH, HEIGHT);
    fprintf(file, "255\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(file, "%d %d %d\n", img->pixels[i][j].r, img->pixels[i][j].g, img->pixels[i][j].b);
        }
    }
    fclose(file);
}

int main() {
    image img;
    init_image(&img);

    // Draw a happy face
    pixel yellow = {255, 255, 0};
    pixel black = {0, 0, 0};
    pixel white = {255, 255, 255};

    draw_circle(&img, 50, 50, 25, yellow);
    draw_circle(&img, 30, 40, 5, black);
    draw_circle(&img, 70, 40, 5, black);
    draw_line(&img, 40, 60, 60, 60, black);

    write_image(&img, "happy.ppm");

    return 0;
}