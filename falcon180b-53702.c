//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: innovative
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

void init_palette() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, Color color) {
    int index = (y * WIDTH + x) * 3;
    printf("%c%c%c", color.r, color.g, color.b);
}

int main() {
    srand(time(NULL));
    init_palette();

    int x, y, color_index;
    while (1) {
        system("clear");
        for (y = 0; y < HEIGHT; y++) {
            for (x = 0; x < WIDTH; x++) {
                color_index = rand() % MAX_COLORS;
                draw_pixel(x, y, palette[color_index]);
            }
        }
        printf("\n");
        fflush(stdout);
        usleep(10000);
    }

    return 0;
}