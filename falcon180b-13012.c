//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: minimalist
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

    palette[num_colors++] = (Color){0, 0, 0};
    palette[num_colors++] = (Color){255, 0, 0};
    palette[num_colors++] = (Color){0, 255, 0};
    palette[num_colors++] = (Color){255, 255, 0};
    palette[num_colors++] = (Color){0, 0, 255};
    palette[num_colors++] = (Color){255, 0, 255};
}

void generate_art() {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int color_index = rand() % num_colors;

            printf("%c", 219 + (palette[color_index].r >> 4) + ((palette[color_index].r & 0x0f) << 4) +
                ((palette[color_index].g & 0xf0) << 2) + ((palette[color_index].g & 0x0f) << 6) +
                (palette[color_index].b >> 4) + ((palette[color_index].b & 0x0f) << 4));
        }

        printf("\n");
    }
}

int main() {
    init_palette();
    generate_art();

    return 0;
}