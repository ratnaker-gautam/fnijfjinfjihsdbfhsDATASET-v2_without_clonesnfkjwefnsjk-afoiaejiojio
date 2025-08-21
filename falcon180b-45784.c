//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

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

void generate_art() {
    FILE *fp = fopen("art.png", "wb");
    if (fp == NULL) {
        printf("Error creating file\n");
        exit(1);
    }

    unsigned char header[54] = {
        0x47, 0x49, 0x46, 0x38, 0x39, 0x61, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0
    };

    fwrite(header, 1, 54, fp);

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int color_index = rand() % num_colors;
            Color c = palette[color_index];
            unsigned char pixel = (c.r << 16) | (c.g << 8) | c.b;
            fwrite(&pixel, 1, 1, fp);
        }
    }

    fclose(fp);
}

int main() {
    init_palette();
    generate_art();
    return 0;
}