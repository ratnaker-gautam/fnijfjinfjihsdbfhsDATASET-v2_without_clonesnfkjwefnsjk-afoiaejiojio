//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLORS];
int num_colors = 0;

void init_palette() {
    srand(time(NULL));

    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }

    num_colors = MAX_COLORS;
}

void generate_image(char *filename) {
    FILE *fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: Could not create file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = rand() % num_colors;
            Color color = palette[color_index];

            fprintf(fp, "%d %d %d ", color.r, color.g, color.b);
        }
    }

    fclose(fp);
}

int main() {
    init_palette();
    generate_image("image.png");

    return 0;
}