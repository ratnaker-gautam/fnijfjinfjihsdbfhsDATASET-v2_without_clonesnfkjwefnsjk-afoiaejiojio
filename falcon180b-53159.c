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

    num_colors = rand() % (MAX_COLORS - 2) + 2;
}

int get_color(int x, int y) {
    int index = (y * WIDTH + x) % num_colors;
    return index;
}

void set_pixel(int x, int y, Color color) {
    int index = get_color(x, y);
    palette[index].r = color.r;
    palette[index].g = color.g;
    palette[index].b = color.b;
}

void generate_image() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            Color color;
            color.r = rand() % 256;
            color.g = rand() % 256;
            color.b = rand() % 256;

            set_pixel(x, y, color);
        }
    }
}

void save_image(char* filename) {
    FILE* fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = get_color(x, y);
            Color color = palette[index];

            fprintf(fp, "%d %d %d ", color.r, color.g, color.b);
        }
    }

    fclose(fp);
}

int main() {
    init_palette();
    generate_image();
    save_image("image.png");

    return 0;
}