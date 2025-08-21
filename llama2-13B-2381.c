//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 16

typedef struct {
    int x, y;
    int color;
} Pixel;

typedef struct {
    Pixel pixels[WIDTH * HEIGHT];
} Image;

void initImage(Image *image) {
    memset(image->pixels, 0, WIDTH * HEIGHT * sizeof(Pixel));
}

void drawPixel(Image *image, int x, int y, int color) {
    image->pixels[x + y * WIDTH].color = color;
}

void drawLine(Image *image, int x1, int y1, int x2, int y2, int color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int stepx = x2 > x1 ? 1 : -1;
    int stepy = y2 > y1 ? 1 : -1;
    int error = 0;

    while (error <= dx) {
        drawPixel(image, x1, y1, color);
        error += stepy;
        y1 += stepy;
        x1 += stepx;
    }
}

void drawRectangle(Image *image, int x, int y, int width, int height, int color) {
    drawLine(image, x, y, x + width, y, color);
    drawLine(image, x, y + height, x + width, y + height, color);
    drawLine(image, x, y, x, y + height, color);
    drawLine(image, x + width, y, x + width, y + height, color);
}

void drawCircle(Image *image, int x, int y, int radius, int color) {
    int f = 1 - radius;
    int x1 = x - radius;
    int y1 = y - radius;
    int x2 = x1 + radius;
    int y2 = y1 + radius;

    while (x1 >= 0 && y1 >= 0 && x1 < WIDTH && y1 < HEIGHT) {
        drawPixel(image, x1, y1, color);
        x1 += 2 * f * (x2 - x1);
        y1 += 2 * f * (y2 - y1);
    }
}

void updateImage(Image *image) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (image->pixels[i].color == 0) {
            image->pixels[i].color = rand() % MAX_COLORS;
        }
    }
}

int main() {
    Image image;
    initImage(&image);

    drawRectangle(&image, 100, 100, 200, 100, 0xFF0000); // Draw a red rectangle
    drawCircle(&image, 300, 300, 50, 0x00FF00); // Draw a green circle
    drawLine(&image, 400, 100, 600, 100, 0x0000FF); // Draw a blue line

    updateImage(&image);

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (image.pixels[i].color == 0) {
            image.pixels[i].color = rand() % MAX_COLORS;
        }
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image.pixels[i + j * WIDTH].color);
        }
        printf("\n");
    }

    return 0;
}