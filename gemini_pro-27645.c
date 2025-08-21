//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef float f32;
typedef double f64;

#define WIDTH 256
#define HEIGHT 256
#define PALETTE_SIZE 256
#define MAX_COLOR 255

typedef struct {
    u8 r, g, b;
} Color;

typedef struct {
    Color palette[PALETTE_SIZE];
    u8 data[WIDTH * HEIGHT];
} Image;

Image image;

void init_image() {
    for (u32 i = 0; i < PALETTE_SIZE; i++) {
        image.palette[i].r = i;
        image.palette[i].g = i;
        image.palette[i].b = i;
    }
    for (u32 i = 0; i < WIDTH * HEIGHT; i++) {
        image.data[i] = 0;
    }
}

void set_pixel(u32 x, u32 y, u8 color) {
    if (x >= WIDTH || y >= HEIGHT) {
        return;
    }
    image.data[y * WIDTH + x] = color;
}

void draw_line(u32 x0, u32 y0, u32 x1, u32 y1, u8 color) {
    s32 dx = x1 - x0;
    s32 dy = y1 - y0;
    s32 steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    f32 xinc = dx / (f32)steps;
    f32 yinc = dy / (f32)steps;
    f32 x = x0;
    f32 y = y0;
    for (s32 i = 0; i < steps; i++) {
        set_pixel(round(x), round(y), color);
        x += xinc;
        y += yinc;
    }
}

void draw_circle(u32 x0, u32 y0, u32 radius, u8 color) {
    s32 x = 0;
    s32 y = radius;
    s32 p = 3 - 2 * radius;
    while (x < y) {
        set_pixel(x0 + x, y0 + y, color);
        set_pixel(x0 - x, y0 + y, color);
        set_pixel(x0 + x, y0 - y, color);
        set_pixel(x0 - x, y0 - y, color);
        set_pixel(x0 + y, y0 + x, color);
        set_pixel(x0 - y, y0 + x, color);
        set_pixel(x0 + y, y0 - x, color);
        set_pixel(x0 - y, y0 - x, color);
        if (p < 0) {
            p += 4 * x + 6;
        } else {
            p += 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

void draw_triangle(u32 x0, u32 y0, u32 x1, u32 y1, u32 x2, u32 y2, u8 color) {
    draw_line(x0, y0, x1, y1, color);
    draw_line(x1, y1, x2, y2, color);
    draw_line(x2, y2, x0, y0, color);
}

void draw_rectangle(u32 x0, u32 y0, u32 x1, u32 y1, u8 color) {
    draw_line(x0, y0, x1, y0, color);
    draw_line(x1, y0, x1, y1, color);
    draw_line(x1, y1, x0, y1, color);
    draw_line(x0, y1, x0, y0, color);
}

void draw_image(FILE *f) {
    fprintf(f, "P3\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR);
    for (u32 y = 0; y < HEIGHT; y++) {
        for (u32 x = 0; x < WIDTH; x++) {
            Color color = image.palette[image.data[y * WIDTH + x]];
            fprintf(f, "%d %d %d ", color.r, color.g, color.b);
        }
        fprintf(f, "\n");
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    init_image();
    draw_line(0, 0, WIDTH - 1, HEIGHT - 1, 255);
    draw_line(WIDTH - 1, 0, 0, HEIGHT - 1, 255);
    draw_circle(WIDTH / 2, HEIGHT / 2, WIDTH / 4, 255);
    draw_triangle(WIDTH / 2, HEIGHT / 2, WIDTH / 2 + WIDTH / 4, HEIGHT / 2 + HEIGHT / 4, WIDTH / 2 - WIDTH / 4, HEIGHT / 2 + HEIGHT / 4, 255);
    draw_rectangle(WIDTH / 4, HEIGHT / 4, WIDTH - WIDTH / 4, HEIGHT - HEIGHT / 4, 255);
    FILE *f = fopen(argv[1], "w");
    if (f == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }
    draw_image(f);
    fclose(f);
    return EXIT_SUCCESS;
}