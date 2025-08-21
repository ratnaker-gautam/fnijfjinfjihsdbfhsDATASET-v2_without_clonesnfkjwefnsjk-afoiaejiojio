//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_COLORS 16

typedef struct {
    int r, g, b;
} Color;

Color colors[MAX_COLORS] = {{0, 0, 0}, {255, 0, 0}, {0, 255, 0}, {255, 255, 0}, {0, 0, 255}, {255, 0, 255}, {0, 255, 255}, {255, 255, 255}, {128, 0, 0}, {0, 128, 0}, {128, 128, 0}, {0, 0, 128}, {128, 0, 128}, {0, 128, 128}, {128, 128, 128}, {64, 64, 64}};

void init_colors() {
    srand(time(NULL));
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, Color color) {
    printf("\x1b[38;2;%d;%d;%dm ", color.r, color.g, color.b);
}

void clear_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("\x1b[0m ");
        }
        printf("\n");
    }
}

int main() {
    init_colors();
    int x = 0, y = 0, dx = 1, dy = 0;

    while (1) {
        clear_screen();
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                draw_pixel(x, y, colors[rand() % MAX_COLORS]);
                x++;
                if (x == WIDTH) {
                    x = 0;
                    y++;
                    if (y == HEIGHT) {
                        y = 0;
                    }
                }
            }
        }
        usleep(10000);
        if (dx == 1) {
            dy = (rand() % 2)? -1 : 1;
            dx = 0;
        } else {
            dy = 0;
            dx = (rand() % 2)? -1 : 1;
        }
        x += dx;
        y += dy;
    }

    return 0;
}