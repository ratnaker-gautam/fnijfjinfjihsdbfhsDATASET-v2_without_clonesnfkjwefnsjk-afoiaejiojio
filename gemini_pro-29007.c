//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: future-proof
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

#define WIDTH  256
#define HEIGHT 256

typedef struct {
    uint8_t r, g, b;
} Color;

typedef struct {
    Color* pixels;
    int width;
    int height;
} Image;

Image* create_image(int width, int height) {
    Image* image = malloc(sizeof(Image));
    if (image == NULL) return NULL;

    image->width = width;
    image->height = height;

    image->pixels = malloc(width * height * sizeof(Color));
    if (image->pixels == NULL) {
        free(image);
        return NULL;
    }

    return image;
}

void destroy_image(Image* image) {
    if (image == NULL) return;

    free(image->pixels);
    free(image);
}

Color color(uint8_t r, uint8_t g, uint8_t b) {
    Color color = {r, g, b};
    return color;
}

void set_pixel(Image* image, int x, int y, Color color) {
    if (x < 0 || x >= image->width) return;
    if (y < 0 || y >= image->height) return;

    image->pixels[(y * image->width) + x] = color;
}

Color get_pixel(Image* image, int x, int y) {
    if (x < 0 || x >= image->width) return color(0, 0, 0);
    if (y < 0 || y >= image->height) return color(0, 0, 0);

    return image->pixels[(y * image->width) + x];
}

void draw_line(Image* image, int x1, int y1, int x2, int y2, Color color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int err = dx - dy;

    while (true) {
        set_pixel(image, x1, y1, color);

        if (x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx) { err += dx; y1 += sy; }
    }
}

void draw_circle(Image* image, int x, int y, int radius, Color color) {
    int x0 = x;
    int y0 = y;

    int f = 1 - radius;
    int ddF_x = 1;
    int ddF_y = -2 * radius;
    int x1 = 0;
    int y1 = radius;

    while (x1 < y1) {
        set_pixel(image, x0 + x1, y0 + y1, color);
        set_pixel(image, x0 - x1, y0 + y1, color);
        set_pixel(image, x0 + x1, y0 - y1, color);
        set_pixel(image, x0 - x1, y0 - y1, color);
        set_pixel(image, x0 + y1, y0 + x1, color);
        set_pixel(image, x0 - y1, y0 + x1, color);
        set_pixel(image, x0 + y1, y0 - x1, color);
        set_pixel(image, x0 - y1, y0 - x1, color);

        if (f >= 0) {
            y1--;
            ddF_y += 2;
            f += ddF_y;
        }

        x1++;
        ddF_x += 2;
        f += ddF_x;
    }
}

void fill(Image* image, int x, int y, Color color) {
    if (x < 0 || x >= image->width) return;
    if (y < 0 || y >= image->height) return;

    Color old_color = get_pixel(image, x, y);
    if (old_color.r == color.r && old_color.g == color.g && old_color.b == color.b) return;

    set_pixel(image, x, y, color);

    fill(image, x + 1, y, color);
    fill(image, x - 1, y, color);
    fill(image, x, y + 1, color);
    fill(image, x, y - 1, color);
}

void save_image(Image* image, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) return;

    fprintf(file, "P3\n");
    fprintf(file, "%d %d\n", image->width, image->height);
    fprintf(file, "255\n");

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            Color color = get_pixel(image, x, y);
            fprintf(file, "%d %d %d ", color.r, color.g, color.b);
        }

        fprintf(file, "\n");
    }

    fclose(file);
}

int main() {
    Image* image = create_image(WIDTH, HEIGHT);
    if (image == NULL) return EXIT_FAILURE;

    draw_line(image, 0, 0, WIDTH - 1, HEIGHT - 1, color(255, 255, 255));
    draw_line(image, 0, HEIGHT - 1, WIDTH - 1, 0, color(255, 255, 255));

    draw_circle(image, WIDTH / 2, HEIGHT / 2, 50, color(255, 255, 255));

    fill(image, WIDTH / 2, HEIGHT / 2, color(255, 0, 0));

    save_image(image, "output.ppm");

    destroy_image(image);

    return EXIT_SUCCESS;
}