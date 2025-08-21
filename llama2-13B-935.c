//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: innovative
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
    RGB pixels[HEIGHT][WIDTH];
} Image;

void init_image(Image* image) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image->pixels[i][j].red = i % 2 == 0 ? 0 : 255;
            image->pixels[i][j].green = i % 3 == 0 ? 0 : 255;
            image->pixels[i][j].blue = i % 5 == 0 ? 0 : 255;
        }
    }
}

void draw_line(Image* image, int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int step = dx > 0 ? 1 : 0;
    int y = y1;

    for (int x = x1; x <= x2; x++) {
        image->pixels[y][x].red = step * (y % 2 == 0 ? 0 : 255);
        image->pixels[y][x].green = step * (y % 3 == 0 ? 0 : 255);
        image->pixels[y][x].blue = step * (y % 5 == 0 ? 0 : 255);
        step++;
    }
}

void draw_rectangle(Image* image, int x, int y, int width, int height) {
    draw_line(image, x, y, x + width, y);
    draw_line(image, x, y, x, y + height);
    draw_line(image, x + width, y, x + width, y + height);
    draw_line(image, x, y + height, x + width, y + height);
}

void draw_circle(Image* image, int x, int y, int radius) {
    int factor = 1 - radius;
    int step = 0;

    for (int x1 = x - radius; x1 <= x + radius; x1++) {
        for (int y1 = y - radius; y1 <= y + radius; y1++) {
            if (x1 * x1 + y1 * y1 <= radius * radius) {
                image->pixels[y1][x1].red = factor * (y1 % 2 == 0 ? 0 : 255);
                image->pixels[y1][x1].green = factor * (y1 % 3 == 0 ? 0 : 255);
                image->pixels[y1][x1].blue = factor * (y1 % 5 == 0 ? 0 : 255);
                step++;
            }
        }
    }
}

int main() {
    Image image;
    init_image(&image);

    draw_rectangle(&image, 100, 100, 300, 200);
    draw_circle(&image, 250, 250, 100);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d", image.pixels[i][j].red);
            printf(" ");
        }
        printf("\n");
    }

    return 0;
}