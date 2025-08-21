//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_PIXELS 2000

enum pixel_color {
    BLACK,
    WHITE,
    RED,
    GREEN,
    BLUE,
    YELLOW,
    CYAN,
    MAGENTA
};

struct pixel {
    int x;
    int y;
    enum pixel_color color;
};

void draw_pixel(struct pixel p) {
    printf("\x1b[38;2;%d;%d;%dm ", p.color, p.color, p.color);
    printf("\x1b[48;2;%d;%d;%dm ", p.color, p.color, p.color);
    printf("\x1b[0m ");
}

void draw_pixels(struct pixel pixels[], int count) {
    for (int i = 0; i < count; ++i) {
        draw_pixel(pixels[i]);
    }
}

int main() {
    srand(time(NULL));

    struct pixel pixels[MAX_PIXELS];
    int count = 0;

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            enum pixel_color color;

            if (rand() % 2 == 0) {
                color = BLACK;
            } else {
                color = WHITE;
            }

            pixels[count++] = (struct pixel) {.x = x,.y = y,.color = color };
        }
    }

    draw_pixels(pixels, count);

    return 0;
}