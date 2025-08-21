//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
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
    num_colors = 0;

    palette[num_colors++] = (Color){0, 0, 0}; // black
    palette[num_colors++] = (Color){255, 0, 0}; // red
    palette[num_colors++] = (Color){0, 255, 0}; // green
    palette[num_colors++] = (Color){0, 0, 255}; // blue

    for (int i = 4; i < MAX_COLORS; i++) {
        int r = rand() % 256;
        int g = rand() % 256;
        int b = rand() % 256;
        palette[num_colors++] = (Color){r, g, b};
    }
}

void print_pixel(int x, int y, Color color) {
    printf("\033[48;2;%d;%d;%dm ", color.r, color.g, color.b);
}

void clear_screen() {
    printf("\033[H\033[2J");
}

int main() {
    init_palette();
    clear_screen();

    int x = 0;
    int y = 0;
    int dx = 1;
    int dy = 0;

    while (1) {
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                print_pixel(i, j, palette[rand() % num_colors]);
            }
        }

        printf("\033[0;0H");

        if (x + dx >= WIDTH - 1 || x + dx < 0 || y + dy >= HEIGHT - 1 || y + dy < 0) {
            dx = -dx;
            dy = -dy;
        }

        x += dx;
        y += dy;

        usleep(10000);
    }

    return 0;
}