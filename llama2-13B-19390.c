//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define BITS_PER_PIXEL 32

typedef struct {
    unsigned char red, green, blue;
} RGB;

typedef struct {
    RGB pixels[WIDTH * HEIGHT];
} Image;

void init_image(Image *image) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image->pixels[i].red = (unsigned char)rand() % 256;
        image->pixels[i].green = (unsigned char)rand() % 256;
        image->pixels[i].blue = (unsigned char)rand() % 256;
    }
}

void draw_line(Image *image, int x1, int y1, int x2, int y2) {
    for (int i = x1; i <= x2; i++) {
        image->pixels[y1 * WIDTH * BITS_PER_PIXEL + i].red = (unsigned char)255;
    }
    for (int i = y1; i <= y2; i++) {
        image->pixels[i * WIDTH * BITS_PER_PIXEL + x1].red = (unsigned char)255;
    }
}

void draw_circle(Image *image, int x, int y, int radius) {
    int x1 = x - radius;
    int y1 = y - radius;
    int x2 = x + radius;
    int y2 = y + radius;
    draw_line(image, x1, y1, x2, y2);
    draw_line(image, x1, y2, x2, y1);
}

void draw_ellipse(Image *image, int x, int y, int a, int b) {
    int x1 = x - a;
    int y1 = y - b;
    int x2 = x + a;
    int y2 = y + b;
    draw_line(image, x1, y1, x2, y2);
    draw_line(image, x1, y2, x2, y1);
    draw_line(image, x1, y1, x2, y2);
}

void display_image(Image *image) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        printf("%02x%02x%02x", image->pixels[i].red, image->pixels[i].green, image->pixels[i].blue);
    }
    printf("\n");
}

int main() {
    Image image;
    init_image(&image);
    draw_circle(&image, 100, 100, 50);
    draw_ellipse(&image, 200, 200, 100, 50);
    display_image(&image);
    return 0;
}