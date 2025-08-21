//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: high level of detail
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

    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;

        if (palette[i].r == 0 && palette[i].g == 0 && palette[i].b == 0) {
            i--;
            continue;
        }

        num_colors++;
    }
}

void generate_art() {
    int art[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            art[y][x] = rand() % num_colors;
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("#%02X%02X%02X ", palette[art[y][x]].r, palette[art[y][x]].g, palette[art[y][x]].b);
        }
        printf("\n");
    }
}

int main() {
    init_palette();
    generate_art();

    return 0;
}