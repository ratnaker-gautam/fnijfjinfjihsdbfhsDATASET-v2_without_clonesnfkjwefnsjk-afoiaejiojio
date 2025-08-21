//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define CHAR_WIDTH 6
#define CHAR_HEIGHT 8

void draw_pixel(int x, int y, int color) {
    printf("\x1b[H\x1b[2J");
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int xx = j * CHAR_WIDTH + x;
            int yy = i * CHAR_HEIGHT + y;
            if (xx >= 0 && xx < WIDTH * CHAR_WIDTH && yy >= 0 && yy < HEIGHT * CHAR_HEIGHT) {
                printf("\x1b[38;2;%d;%d;%dm ", color >> 16, (color >> 8) & 0xFF, color & 0xFF);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int bg_color = rand() % 0x1000000;
    int fg_color = rand() % 0x1000000;

    draw_pixel(0, 0, bg_color);

    int x = 0;
    int y = 0;
    int dx = 1;
    int dy = 0;

    while (1) {
        draw_pixel(x, y, fg_color);

        if (x == WIDTH - 1 || y == HEIGHT - 1) {
            dx = -dx;
            dy = -dy;
        }

        x += dx;
        y += dy;

        if (dx == 0 && dy == 0) {
            dx = (rand() % 3) - 1;
            dy = (rand() % 3) - 1;
        }
    }

    return 0;
}