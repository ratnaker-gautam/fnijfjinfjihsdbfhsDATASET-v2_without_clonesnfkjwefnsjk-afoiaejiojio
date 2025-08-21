//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define BITS_PER_PIXEL 24

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} RGB;

typedef struct {
    RGB pixel[HEIGHT][WIDTH];
} Image;

void init_image(Image* image) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image->pixel[i][j].red = rand() % 255;
            image->pixel[i][j].green = rand() % 255;
            image->pixel[i][j].blue = rand() % 255;
        }
    }
}

void draw_line(Image* image, int x1, int y1, int x2, int y2) {
    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            image->pixel[j][i].red = image->pixel[j][i - 1].red;
            image->pixel[j][i].green = image->pixel[j][i - 1].green;
            image->pixel[j][i].blue = image->pixel[j][i - 1].blue;
        }
    }
}

void draw_rectangle(Image* image, int x, int y, int width, int height) {
    for (int i = x; i <= x + width; i++) {
        for (int j = y; j <= y + height; j++) {
            image->pixel[j][i].red = image->pixel[j][i - 1].red;
            image->pixel[j][i].green = image->pixel[j][i - 1].green;
            image->pixel[j][i].blue = image->pixel[j][i - 1].blue;
        }
    }
}

void clear_image(Image* image) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image->pixel[i][j].red = 0;
            image->pixel[i][j].green = 0;
            image->pixel[i][j].blue = 0;
        }
    }
}

void display_image(Image* image) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d, %d, %d ", image->pixel[i][j].red, image->pixel[i][j].green, image->pixel[i][j].blue);
        }
        printf("\n");
    }
}

int main() {
    Image image;
    init_image(&image);

    draw_line(&image, 0, 0, WIDTH, HEIGHT);
    draw_rectangle(&image, 100, 100, 200, 100);
    clear_image(&image);

    display_image(&image);

    return 0;
}