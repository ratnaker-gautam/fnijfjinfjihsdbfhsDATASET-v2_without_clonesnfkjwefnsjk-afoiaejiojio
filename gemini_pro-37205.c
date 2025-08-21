//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel pixels[WIDTH * HEIGHT];

void draw_line(int x1, int y1, int x2, int y2, pixel color) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    float x_inc = dx / (float)steps;
    float y_inc = dy / (float)steps;
    float x = x1;
    float y = y1;
    for (int i = 0; i < steps; i++) {
        pixels[(int)(x + 0.5) + (int)(y + 0.5) * WIDTH] = color;
        x += x_inc;
        y += y_inc;
    }
}

void draw_circle(int x, int y, int radius, pixel color) {
    int x0 = x - radius;
    int y0 = y - radius;
    int x1 = x + radius;
    int y1 = y + radius;
    for (int i = x0; i <= x1; i++) {
        for (int j = y0; j <= y1; j++) {
            if ((i - x) * (i - x) + (j - y) * (j - y) <= radius * radius) {
                pixels[i + j * WIDTH] = color;
            }
        }
    }
}

void draw_rectangle(int x, int y, int width, int height, pixel color) {
    for (int i = x; i < x + width; i++) {
        for (int j = y; j < y + height; j++) {
            pixels[i + j * WIDTH] = color;
        }
    }
}

void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3, pixel color) {
    draw_line(x1, y1, x2, y2, color);
    draw_line(x2, y2, x3, y3, color);
    draw_line(x3, y3, x1, y1, color);
}

void save_image(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error opening file %s\n", filename);
        return;
    }
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(pixels, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main() {
    // Initialize the pixel array
    memset(pixels, 0, sizeof(pixels));

    // Draw some shapes
    draw_line(100, 100, 200, 200, (pixel){255, 0, 0});
    draw_circle(300, 300, 50, (pixel){0, 255, 0});
    draw_rectangle(400, 400, 100, 100, (pixel){0, 0, 255});
    draw_triangle(500, 500, 600, 500, 550, 600, (pixel){255, 255, 0});

    // Save the image
    save_image("image.ppm");

    return 0;
}