//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

void init_image(Color* image) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i * HEIGHT + j] = (Color) { 0, 0, 0 };
        }
    }
}

void add_watermark(Color* image, Point watermark_pos, Color watermark_color) {
    int x = watermark_pos.x;
    int y = watermark_pos.y;
    int r = watermark_color.r;
    int g = watermark_color.g;
    int b = watermark_color.b;

    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            int index = (y + i) * WIDTH + x + j;
            if (index >= 0 && index < WIDTH * HEIGHT) {
                image[index] = (Color) { r, g, b };
            }
        }
    }
}

void save_image(Color* image, char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fputc(image[i * HEIGHT + j].r, fp);
            fputc(image[i * HEIGHT + j].g, fp);
            fputc(image[i * HEIGHT + j].b, fp);
        }
    }

    fclose(fp);
}

int main() {
    Color image[WIDTH * HEIGHT];
    init_image(image);

    Point watermark_pos = { 100, 100 };
    Color watermark_color = { 255, 0, 0 };

    add_watermark(image, watermark_pos, watermark_color);

    save_image(image, "watermarked_image.bmp");

    return 0;
}