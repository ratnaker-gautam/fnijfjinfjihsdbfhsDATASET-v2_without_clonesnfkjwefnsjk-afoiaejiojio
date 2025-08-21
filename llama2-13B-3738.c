//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480

typedef struct {
    int x;
    int y;
    int width;
    int height;
    unsigned char pixel[WIDTH * HEIGHT];
} Image;

void load_image(Image *image, char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    fread(image->pixel, 1, WIDTH * HEIGHT, file);
    fclose(file);
}

void draw_line(Image *image, int x1, int y1, int x2, int y2) {
    int x = x1, y = y1;
    while (x < x2) {
        image->pixel[y * WIDTH + x] = 255;
        x++;
    }
}

void draw_rectangle(Image *image, int x, int y, int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            image->pixel[j * WIDTH + x] = 255;
        }
        x++;
    }
}

void draw_circle(Image *image, int x, int y, int radius) {
    int x1 = x - radius;
    int y1 = y - radius;
    int x2 = x + radius;
    int y2 = y + radius;
    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            image->pixel[j * WIDTH + i] = 255;
        }
    }
}

void draw_text(Image *image, char *text, int x, int y) {
    int i = 0;
    while (text[i]) {
        draw_line(image, x, y + i, x + 1, y + i + 10);
        draw_line(image, x + 1, y + i, x + 2, y + i + 10);
        draw_line(image, x, y + i + 10, x + 1, y + i + 20);
        draw_line(image, x + 1, y + i + 10, x + 2, y + i + 20);
        i++;
    }
}

void save_image(Image *image, char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    fwrite(image->pixel, 1, WIDTH * HEIGHT, file);
    fclose(file);
}

int main() {
    Image image;
    load_image(&image, "example.bmp");

    draw_rectangle(&image, 100, 100, 200, 100);
    draw_circle(&image, 250, 250, 50);
    draw_text(&image, "Hello, World!", 300, 300);

    save_image(&image, "output.bmp");

    return 0;
}