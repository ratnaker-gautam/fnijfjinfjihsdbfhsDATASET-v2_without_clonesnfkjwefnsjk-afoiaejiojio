//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: statistical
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
    num_colors = 0;
}

void add_color(int r, int g, int b) {
    if (num_colors >= MAX_COLORS) {
        return;
    }
    palette[num_colors].r = r;
    palette[num_colors].g = g;
    palette[num_colors].b = b;
    num_colors++;
}

void generate_image(char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not create file %s\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    int pixel_index = 0;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color color = palette[pixel_index % num_colors];
            fprintf(fp, "%d %d %d ", color.r, color.g, color.b);
            pixel_index++;
        }
    }

    fclose(fp);
}

int main() {
    init_palette();

    add_color(255, 0, 0); // Red
    add_color(0, 255, 0); // Green
    add_color(0, 0, 255); // Blue

    generate_image("image.png");

    return 0;
}