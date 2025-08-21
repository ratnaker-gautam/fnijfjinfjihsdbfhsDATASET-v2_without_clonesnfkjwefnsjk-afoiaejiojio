//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define BORDER 10

// Color definitions
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4
#define YELLOW 5
#define MAGENTA 6
#define CYAN 7

typedef struct {
    int x, y;
    int color;
} Pixel;

void init(Pixel *pixels) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i].x = rand() % WIDTH + BORDER;
        pixels[i].y = rand() % HEIGHT + BORDER;
        pixels[i].color = rand() % 8;
    }
}

void draw(Pixel *pixels, int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            int index = j * width + i;
            setpixel(pixels[index].x, pixels[index].y, pixels[index].color);
        }
    }
}

void setpixel(int x, int y, int color) {
    printf("\033[38;2;%d;%d;%dm ", color, x, y);
}

int main() {
    srand(time(NULL));
    Pixel pixels[WIDTH * HEIGHT];
    init(pixels);
    draw(pixels, WIDTH, HEIGHT);
    return 0;
}