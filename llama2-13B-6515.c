//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: scalable
// Scalable C Image Editor
// Version 1.0.0

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef struct {
    int x, y, width, height;
} Rectangle;

typedef struct {
    int r, g, b, a;
} Color;

typedef struct {
    Rectangle bounds;
    Color color;
} Brush;

typedef struct {
    Rectangle bounds;
    int image[WINDOW_WIDTH * WINDOW_HEIGHT];
} Image;

void init_image(Image *image) {
    memset(image->image, 0, sizeof(image->image));
}

void draw_rectangle(Image *image, Rectangle rect) {
    for (int y = rect.y; y < rect.y + rect.height; y++) {
        for (int x = rect.x; x < rect.x + rect.width; x++) {
            image->image[y * WINDOW_WIDTH * 3 + x * 3] = 255;
        }
    }
}

void draw_line(Image *image, int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int stepx = x2 > x1 ? 1 : -1;
    int stepy = y2 > y1 ? 1 : -1;
    int x = x1, y = y1;

    while (x != x2 || y != y2) {
        image->image[y * WINDOW_WIDTH * 3 + x * 3] = (x == x1 && y == y1) ? 255 : 0;

        if (dx < dy) {
            x += stepx;
            dx -= dy;
            dy = 0;
        } else {
            y += stepy;
            dy -= dx;
            dx = 0;
        }
    }
}

void fill_rectangle(Image *image, Rectangle rect, Color color) {
    for (int y = rect.y; y < rect.y + rect.height; y++) {
        for (int x = rect.x; x < rect.x + rect.width; x++) {
            image->image[y * WINDOW_WIDTH * 3 + x * 3] = color.r;
        }
    }
}

void clear_image(Image *image) {
    memset(image->image, 0, sizeof(image->image));
}

int main() {
    Image image;
    init_image(&image);

    Rectangle rect = {0, 0, 100, 100};
    Color color = {255, 0, 0};

    draw_rectangle(&image, rect);
    fill_rectangle(&image, rect, color);

    // Add more functions and drawings here

    return 0;
}