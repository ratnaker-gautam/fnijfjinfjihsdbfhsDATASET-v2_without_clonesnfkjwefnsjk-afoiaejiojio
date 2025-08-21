//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLORS];
int num_colors;

void init_palette() {
    srand(time(NULL));
    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    num_colors = MAX_COLORS;
}

void draw_pixel(int x, int y, Color color) {
    int index = y * WIDTH + x;
    printf("%c%c%c", color.r, color.g, color.b);
}

int main() {
    init_palette();

    int x = 0;
    int y = 0;
    int dx = 1;
    int dy = 1;

    while (1) {
        system("clear");
        for (int i = 0; i < num_colors; i++) {
            printf("\33[38;5;%dm ", i);
        }
        printf("\n");

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                draw_pixel(x, y, palette[i % num_colors]);
                x++;
            }
            x = 0;
            y++;
        }

        if (y == HEIGHT - 1) {
            dy = -1;
        } else if (y == 0) {
            dy = 1;
        }

        if (x == WIDTH - 1) {
            dx = -1;
        } else if (x == 0) {
            dx = 1;
        }

        usleep(100000);
    }

    return 0;
}