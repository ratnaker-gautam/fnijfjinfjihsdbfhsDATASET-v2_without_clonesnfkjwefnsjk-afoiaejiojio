//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480

typedef struct {
    int x;
    int y;
    int width;
    int height;
    unsigned char *pixel;
} Image;

Image *load_image(const char *file_name) {
    Image *image = (Image *)malloc(sizeof(Image));
    image->x = 0;
    image->y = 0;
    image->width = WIDTH;
    image->height = HEIGHT;
    image->pixel = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    FILE *file = fopen(file_name, "rb");
    fread(image->pixel, 3, WIDTH * HEIGHT, file);
    fclose(file);
    return image;
}

void draw_line(Image *image, int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int stepx = 1;
    int stepy = 1;
    if (dx < 0) {
        stepx = -1;
        dx = -dx;
    }
    if (dy < 0) {
        stepy = -1;
        dy = -dy;
    }
    for (int x = x1; x != x2; x += stepx) {
        for (int y = y1; y != y2; y += stepy) {
            image->pixel[(y * WIDTH + x) * 3] = 255;
        }
    }
}

void draw_rectangle(Image *image, int x1, int y1, int x2, int y2) {
    draw_line(image, x1, y1, x2, y1);
    draw_line(image, x1, y2, x2, y2);
    draw_line(image, x1, y1, x1, y2);
    draw_line(image, x2, y1, x2, y2);
}

void draw_circle(Image *image, int x, int y, int radius) {
    int fx = x - radius;
    int fy = y - radius;
    int cx = x + radius;
    int cy = y + radius;
    int x1 = fmin(fx, cx);
    int y1 = fmin(fy, cy);
    int x2 = fmax(fx, cx);
    int y2 = fmax(fy, cy);
    draw_line(image, x1, y1, x2, y2);
    draw_line(image, x1, y2, x2, y1);
}

void draw_text(Image *image, char *text, int x, int y) {
    for (int i = 0; text[i]; i++) {
        int font_width = 10;
        int font_height = 15;
        int font_x = x;
        int font_y = y + (i * font_height);
        draw_rectangle(image, font_x - font_width / 2, font_y - font_height / 2, font_x + font_width / 2, font_y + font_height / 2);
        draw_circle(image, font_x, font_y, font_width / 2);
        draw_line(image, font_x, font_y + font_height, font_x, font_y + 2 * font_height);
        draw_line(image, font_x + font_width, font_y + font_height, font_x + 2 * font_width, font_y + 2 * font_height);
        draw_line(image, font_x, font_y + 2 * font_height, font_x + font_width, font_y + 2 * font_height);
        draw_line(image, font_x + font_width, font_y + 2 * font_height, font_x + 2 * font_width, font_y + font_height);
    }
}

void main() {
    Image *image = load_image("example.bmp");
    int x = 100;
    int y = 100;
    draw_rectangle(image, x, y, x + 200, y + 200);
    draw_circle(image, x, y, 50);
    draw_text(image, "Hello, World!", x + 100, y + 100);
    save_image(image, "example_edited.bmp");
    free(image->pixel);
}

void save_image(Image *image, const char *file_name) {
    FILE *file = fopen(file_name, "wb");
    fwrite(image->pixel, 3, WIDTH * HEIGHT, file);
    fclose(file);
}