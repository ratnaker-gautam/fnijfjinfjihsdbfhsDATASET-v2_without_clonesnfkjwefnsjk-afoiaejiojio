//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <complex.h>
#include <ctype.h>

typedef struct { int x, y; } point;
typedef struct { int width, height; } size;
typedef struct { size dimensions; unsigned char* data; } image;

image create_image(size dimensions) {
    image img;
    img.dimensions = dimensions;
    img.data = malloc(dimensions.height * dimensions.width);
    memset(img.data, 0, dimensions.height * dimensions.width);
    return img;
}

void put_pixel(image* img, int x, int y, unsigned char color) {
    if (x < 0 || y < 0 || x >= img->dimensions.width || y >= img->dimensions.height)
        return;

    img->data[(y * img->dimensions.width) + x] = color;
}

void draw_circle(image* img, point center, int radius, unsigned char color) {
    int x, y, d, dx2, dy2;

    put_pixel(img, center.x, center.y, color);

    dx2 = 3 * radius;
    dy2 = 2 * radius;
    d = radius;

    x = 0;
    y = radius;

    while (x <= y) {
        put_pixel(img, center.x + x, center.y + y, color);
        put_pixel(img, center.x + x, center.y - y, color);
        put_pixel(img, center.x - x, center.y + y, color);
        put_pixel(img, center.x - x, center.y - y, color);

        put_pixel(img, center.x + y, center.y + x, color);
        put_pixel(img, center.x + y, center.y - x, color);
        put_pixel(img, center.x - y, center.y + x, color);
        put_pixel(img, center.x - y, center.y - x, color);

        x++;
        if (d < 0)
            d += dx2;
        else {
            y--;
            d += dy2 - dx2;
        }
    }
}

void save_image(image img, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s for writing.\n", filename);
        exit(1);
    }

    fwrite(&img.dimensions.width, sizeof(int), 1, file);
    fwrite(&img.dimensions.height, sizeof(int), 1, file);

    fwrite(img.data, 1, img.dimensions.width * img.dimensions.height, file);

    fclose(file);
}

int main() {
    size dimensions = {256, 256};
    image img = create_image(dimensions);
    point center = {128, 128};
    int radius = 128;

    draw_circle(
        &img,
        center,
        radius,
        255); // white circle on black background

    save_image(img, "output.bmp");

    free(img.data);

    return 0;
}