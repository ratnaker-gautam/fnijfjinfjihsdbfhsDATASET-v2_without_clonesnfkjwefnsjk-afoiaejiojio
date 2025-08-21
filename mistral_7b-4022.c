//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int r, g, b;
} pixel;

pixel palette[16] = {
    {255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0},
    {0, 255, 255}, {255, 0, 255}, {255, 128, 0}, {128, 128, 128},
    {0, 0, 0}, {128, 0, 0}, {0, 128, 0}, {0, 0, 128}, {128, 128, 0},
    {128, 128, 128}
};

pixel image[WIDTH][HEIGHT];

void draw_line_h(int x1, int y, int x2, int color_index) {
    int x;
    if (x1 > x2) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
    }
    for (x = x1; x <= x2; x++) {
        image[x][y] = palette[color_index];
    }
}

void draw_line_v(int x, int y1, int y2, int color_index) {
    int y;
    if (y1 > y2) {
        int temp = y1;
        y1 = y2;
        y2 = temp;
    }
    for (y = y1; y <= y2; y++) {
        image[x][y] = palette[color_index];
    }
}

void draw_rectangle(int x1, int y1, int x2, int y2, int fill, int color_index) {
    if (fill) {
        for (int x = x1; x <= x2; x++) {
            for (int y = y1; y <= y2; y++) {
                image[x][y] = palette[color_index];
            }
        }
    } else {
        draw_line_h(x1, y1, x1, color_index);
        draw_line_h(x1, y2, x1, color_index);
        draw_line_v(x1, y1, y1, color_index);
        draw_line_v(x2, y1, y1, color_index);
    }
}

void draw_pixel(int x, int y, int color_index) {
    image[x][y] = palette[color_index];
}

int main(void) {
    int i;

    memset(image, 0, sizeof(image));

    draw_rectangle(10, 10, 50, 20, 1, 0);
    draw_rectangle(30, 10, 50, 20, 0, 1);

    draw_pixel(35, 15, 2);

    for (i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d,%d:%d%d%d ", i, j, image[i][j].r, image[i][j].g, image[i][j].b);
        }
        printf("\n");
    }

    return 0;
}