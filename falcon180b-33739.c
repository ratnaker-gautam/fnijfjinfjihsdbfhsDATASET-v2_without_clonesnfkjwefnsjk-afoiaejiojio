//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000
#define MAX_PIXELS (MAX_WIDTH * MAX_HEIGHT)

typedef struct {
    int width;
    int height;
    int pixels[MAX_PIXELS];
} Image;

void create_image(Image* img, int width, int height) {
    img->width = width;
    img->height = height;
    memset(img->pixels, 0, sizeof(img->pixels));
}

void draw_pixel(Image* img, int x, int y, int color) {
    if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
        img->pixels[(y * img->width) + x] = color;
    }
}

void draw_line(Image* img, int x1, int y1, int x2, int y2, int color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = x1 < x2? 1 : -1;
    int sy = y1 < y2? 1 : -1;
    int err = dx - dy;

    while (1) {
        draw_pixel(img, x1, y1, color);

        if (x1 == x2 && y1 == y2) {
            break;
        }

        int e2 = err * 2;

        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }

        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_rectangle(Image* img, int x1, int y1, int x2, int y2, int color) {
    draw_line(img, x1, y1, x2, y1, color);
    draw_line(img, x1, y2, x2, y2, color);
    draw_line(img, x2, y1, x1, y2, color);
    draw_line(img, x2, y2, x1, y1, color);
}

void draw_circle(Image* img, int x, int y, int radius, int color) {
    int xc = x + radius;
    int yc = y + radius;

    for (int i = 0; i <= 2 * radius; i++) {
        int xp = xc + sqrt(pow(radius, 2) - pow(i, 2));
        int yp = yc + sqrt(pow(radius, 2) - pow(i, 2));

        draw_pixel(img, xp, yp, color);
    }
}

void save_image(Image* img, char* filename) {
    FILE* fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: Could not save image to file.\n");
        return;
    }

    fwrite(img->pixels, sizeof(img->pixels), 1, fp);

    fclose(fp);
}

int main() {
    Image img;

    create_image(&img, 500, 500);

    draw_rectangle(&img, 50, 50, 250, 250, 255);
    draw_circle(&img, 300, 250, 100, 0);

    save_image(&img, "example.img");

    return 0;
}