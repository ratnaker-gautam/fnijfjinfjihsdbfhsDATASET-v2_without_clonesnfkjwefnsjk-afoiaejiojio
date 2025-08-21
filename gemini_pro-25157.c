//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

typedef uint8_t byte;
typedef uint32_t pixel;

#define WIDTH 128
#define HEIGHT 128
#define CENTER_X (WIDTH >> 1)
#define CENTER_Y (HEIGHT >> 1)

void draw_pixel(byte arr[HEIGHT][WIDTH], pixel x, pixel y, pixel color) {
    if (x >= WIDTH || y >= HEIGHT) return;
    arr[y][x] = color;
}

void draw_circle(byte arr[HEIGHT][WIDTH], pixel x, pixel y, pixel radius, pixel color) {
    for (pixel i = -radius; i <= radius; i++) {
        for (pixel j = -radius; j <= radius; j++) {
            if (i * i + j * j <= radius * radius) {
                draw_pixel(arr, x + i, y + j, color);
            }
        }
    }
}

void draw_line(byte arr[HEIGHT][WIDTH], pixel x1, pixel y1, pixel x2, pixel y2, pixel color) {
    if (x2 == x1) {
        for (pixel y = y1; y <= y2; y++) {
            draw_pixel(arr, x1, y, color);
        }
    } else if (y2 == y1) {
        for (pixel x = x1; x <= x2; x++) {
            draw_pixel(arr, x, y1, color);
        }
    } else {
        double m = (double)(y2 - y1) / (double)(x2 - x1);
        double b = y1 - m * x1;
        for (pixel x = x1; x <= x2; x++) {
            pixel y = (int)(m * x + b);
            draw_pixel(arr, x, y, color);
        }
    }
}

#define PI 3.14159265
void draw_arc(byte arr[HEIGHT][WIDTH], pixel x, pixel y, pixel radius, pixel start_angle, pixel end_angle, pixel color) {
    for (pixel angle = start_angle; angle <= end_angle; angle++) {
        pixel dx = (int)(radius * cos(angle * PI / 180.0));
        pixel dy = (int)(radius * sin(angle * PI / 180.0));
        draw_pixel(arr, x + dx, y + dy, color);
    }
}

int main() {
    byte arr[HEIGHT][WIDTH];
    for (pixel y = 0; y < HEIGHT; y++) {
        for (pixel x = 0; x < WIDTH; x++) {
            arr[y][x] = 0;
        }
    }

    draw_circle(arr, CENTER_X, CENTER_Y, 50, 0xFF0000);
    draw_circle(arr, CENTER_X, CENTER_Y, 20, 0x00FF00);
    draw_line(arr, CENTER_X - 20, CENTER_Y - 20, CENTER_X + 20, CENTER_Y + 20, 0x0000FF);
    draw_line(arr, CENTER_X + 20, CENTER_Y - 20, CENTER_X - 20, CENTER_Y + 20, 0x0000FF);
    draw_arc(arr, CENTER_X, CENTER_Y, 30, 0, 180, 0xFFFF00);

    FILE *fp = fopen("pixel_art.ppm", "w");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    for (pixel y = 0; y < HEIGHT; y++) {
        for (pixel x = 0; x < WIDTH; x++) {
            fputc(arr[y][x] & 0xFF, fp);
            fputc((arr[y][x] >> 8) & 0xFF, fp);
            fputc((arr[y][x] >> 16) & 0xFF, fp);
        }
    }
    fclose(fp);

    return 0;
}