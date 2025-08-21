//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: puzzling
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
} color_t;

void init_colors(color_t colors[MAX_COLORS]) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

void generate_art(color_t colors[MAX_COLORS], int width, int height, FILE *fp) {
    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            fprintf(fp, "%d,%d,%d\n", colors[rand() % MAX_COLORS].r, colors[rand() % MAX_COLORS].g, colors[rand() % MAX_COLORS].b);
        }
    }
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    color_t colors[MAX_COLORS];
    init_colors(colors);

    char filename[20];
    sprintf(filename, "art_%d.txt", rand() % 1000);

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: Could not create file.\n");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    generate_art(colors, WIDTH, HEIGHT, fp);

    fclose(fp);
    printf("Art generated in %s\n", filename);

    return 0;
}