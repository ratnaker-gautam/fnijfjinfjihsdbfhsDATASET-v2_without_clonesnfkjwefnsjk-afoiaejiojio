//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 200
#define HEIGHT 100
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

void init_rand() {
    srand(time(NULL));
}

Color get_rand_color() {
    Color color;
    color.r = rand() % 256;
    color.g = rand() % 256;
    color.b = rand() % 256;
    return color;
}

void draw_pixel(int x, int y, Color color) {
    printf("*%02x%02x%02x", color.r, color.g, color.b);
}

int main() {
    init_rand();

    Color background_color = get_rand_color();
    Color foreground_color = get_rand_color();

    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (rand() % 2 == 0) {
                draw_pixel(x, y, foreground_color);
            } else {
                draw_pixel(x, y, background_color);
            }
        }
    }

    return 0;
}