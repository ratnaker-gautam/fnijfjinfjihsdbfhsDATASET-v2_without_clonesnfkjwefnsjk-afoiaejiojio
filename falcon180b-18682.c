//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLORS 256

typedef struct {
    int r, g, b;
} Color;

Color palette[MAX_COLORS];
int num_colors;
int image[HEIGHT][WIDTH];

void init_palette() {
    srand(time(NULL));
    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    num_colors = 0;
}

void add_color(int r, int g, int b) {
    if (num_colors >= MAX_COLORS) return;
    palette[num_colors].r = r;
    palette[num_colors].g = g;
    palette[num_colors].b = b;
    num_colors++;
}

void generate_image() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = rand() % num_colors;
            image[y][x] = color_index;
        }
    }
}

void print_image() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = image[y][x];
            Color color = palette[color_index];
            printf("\033[38;2;%d;%d;%dm ", color.r, color.g, color.b);
        }
        printf("\033[0m\n");
    }
}

int main() {
    init_palette();
    add_color(0, 0, 0);
    add_color(255, 255, 255);
    generate_image();
    print_image();
    return 0;
}