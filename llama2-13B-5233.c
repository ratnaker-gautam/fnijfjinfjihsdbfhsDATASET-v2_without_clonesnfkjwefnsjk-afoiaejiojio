//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480
#define MAX_COLORS 256

typedef struct {
    int x, y;
    int color;
} Pixel;

typedef struct {
    Pixel pixels[WIDTH * HEIGHT];
} Image;

void init_image(Image *image) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image->pixels[i * HEIGHT + j].x = i;
            image->pixels[i * HEIGHT + j].y = j;
            image->pixels[i * HEIGHT + j].color = (rand() % MAX_COLORS) + 1;
        }
    }
}

void draw_line(Image *image, int x1, int y1, int x2, int y2) {
    int i, j;
    for (i = x1; i <= x2; i++) {
        for (j = y1; j <= y2; j++) {
            image->pixels[i * HEIGHT + j].color = (rand() % MAX_COLORS) + 1;
        }
    }
}

void draw_circle(Image *image, int x, int y, int radius) {
    int i, j;
    for (i = x - radius; i <= x + radius; i++) {
        for (j = y - radius; j <= y + radius; j++) {
            if (sqrt((i * i) + (j * j)) <= radius) {
                image->pixels[i * HEIGHT + j].color = (rand() % MAX_COLORS) + 1;
            }
        }
    }
}

void draw_ellipse(Image *image, int x, int y, int radius_x, int radius_y) {
    int i, j;
    for (i = x - radius_x; i <= x + radius_x; i++) {
        for (j = y - radius_y; j <= y + radius_y; j++) {
            if (sqrt((i * i) + (j * j)) <= (radius_x * radius_x) + (radius_y * radius_y)) {
                image->pixels[i * HEIGHT + j].color = (rand() % MAX_COLORS) + 1;
            }
        }
    }
}

void draw_rectangle(Image *image, int x, int y, int width, int height) {
    int i, j;
    for (i = x; i <= x + width; i++) {
        for (j = y; j <= y + height; j++) {
            image->pixels[i * HEIGHT + j].color = (rand() % MAX_COLORS) + 1;
        }
    }
}

void display_image(Image *image) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", image->pixels[i * HEIGHT + j].color);
        }
        printf("\n");
    }
}

int main() {
    Image image;
    init_image(&image);

    draw_line(&image, 0, 0, WIDTH, HEIGHT);
    draw_circle(&image, 100, 100, 50);
    draw_ellipse(&image, 200, 200, 100, 50);
    draw_rectangle(&image, 300, 300, 200, 150);

    display_image(&image);

    return 0;
}