//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100 // width of image
#define HEIGHT 100 // height of image
#define MAX_COLORS 256 // maximum number of colors in palette

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLORS]; // color palette
int num_colors = 0; // number of colors in palette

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
    FILE *fp;
    fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Cannot create file\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT); // write header

    int index = 0;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color c = palette[index % num_colors];
            fprintf(fp, "%d %d %d ", c.r, c.g, c.b); // write pixel color
            index++;
        }
    }

    fclose(fp);
}

int main() {
    init_palette();
    generate_image("image.png");
    return 0;
}