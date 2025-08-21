//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_COLORS 16

typedef struct {
    char *name;
    int r, g, b;
} color_t;

color_t colors[MAX_COLORS] = {
    {"black", 0, 0, 0},
    {"dark blue", 0, 0, 128},
    {"dark green", 0, 128, 0},
    {"dark cyan", 0, 128, 128},
    {"dark red", 128, 0, 0},
    {"dark magenta", 128, 0, 128},
    {"dark yellow", 128, 128, 0},
    {"gray", 128, 128, 128},
    {"light blue", 0, 128, 255},
    {"light green", 128, 255, 128},
    {"light cyan", 128, 255, 255},
    {"light red", 255, 128, 128},
    {"light magenta", 255, 128, 255},
    {"light yellow", 255, 255, 128},
    {"white", 255, 255, 255}
};

int num_colors = sizeof(colors) / sizeof(color_t);

void init_colors() {
    srand(time(NULL));
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

void print_pixel(int x, int y, int color_index) {
    color_t *color = &colors[color_index];
    printf("\033[38;2;%d;%d;%dm ", color->r, color->g, color->b);
}

int main() {
    init_colors();

    int x = 0, y = 0;
    int direction = 1;

    while (1) {
        system("clear");

        for (int i = 0; i < num_colors; i++) {
            print_pixel(x, y, i);
            x++;
        }

        x = 0;
        y++;

        if (y == HEIGHT) {
            direction = -1;
        } else if (y == 0) {
            direction = 1;
        }

        usleep(100000);
    }

    return 0;
}