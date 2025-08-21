//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    int x, y;
    int width, height;
    unsigned char *data;
} Image;

void init_image(Image *img, int w, int h) {
    img->x = 0;
    img->y = 0;
    img->width = w;
    img->height = h;
    img->data = malloc(w * h * 3);
}

void draw_line(Image *img, int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int stepx = x2 > x1 ? 1 : -1;
    int stepy = y2 > y1 ? 1 : -1;
    int x = x1, y = y1;

    if (dx > dy) {
        while (x != x2) {
            putPixel(img, x, y, 255);
            if (dx > dy) {
                x += stepx;
            } else {
                y += stepy;
            }
        }
    } else {
        while (y != y2) {
            putPixel(img, x, y, 255);
            if (dx > dy) {
                x += stepx;
            } else {
                y += stepy;
            }
        }
    }
}

void draw_circle(Image *img, int x, int y, int radius) {
    int fx = x - radius;
    int fy = y - radius;
    int dx = x + radius;
    int dy = y + radius;
    int err = (dx - fx) / 2;
    int y_error = (dy - fy) / 2;

    while (err >= 0 && y_error >= 0) {
        putPixel(img, fx, fy, 255);
        err -= y_error;
        fy += y_error;
        if (err <= 0) {
            putPixel(img, dx, fy, 255);
            y_error -= err;
            err = (dx - fx) / 2;
        }
    }
}

void draw_arc(Image *img, int x, int y, int radius, int start, int end) {
    int fx = x - radius;
    int fy = y - radius;
    int dx = x + radius;
    int dy = y + radius;
    int err = (dx - fx) / 2;
    int y_error = (dy - fy) / 2;
    int start_angle = start * M_PI / 180;
    int end_angle = end * M_PI / 180;

    while (err >= 0 && y_error >= 0) {
        int angle = start_angle;
        while (angle < end_angle) {
            putPixel(img, fx + cos(angle) * radius, fy + sin(angle) * radius, 255);
            angle += 0.01;
        }
        err -= y_error;
        fy += y_error;
        if (err <= 0) {
            putPixel(img, dx, fy, 255);
            y_error -= err;
            err = (dx - fx) / 2;
        }
    }
}

void putPixel(Image *img, int x, int y, int color) {
    img->data[y * img->width * 3 + x * 3] = color;
}

void draw_image(Image *img, int x, int y) {
    draw_line(img, x, y, x + img->width, y);
    draw_line(img, x, y, x, y + img->height);
    draw_line(img, x + img->width, y, x + img->width, y + img->height);
    draw_line(img, x, y + img->height, x + img->width, y + img->height);
}

int main() {
    Image img;
    init_image(&img, WIDTH, HEIGHT);

    draw_circle(&img, WIDTH / 2, HEIGHT / 2, 50);
    draw_arc(&img, WIDTH / 2, HEIGHT / 2, 50, 0, 360);
    draw_image(&img, 0, 0);

    printf("Hello, world!");

    return 0;
}