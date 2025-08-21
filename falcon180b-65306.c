//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: inquisitive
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
} color_t;

void init_color_palette(color_t palette[MAX_COLORS]) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
}

void generate_pixel_art(color_t palette[MAX_COLORS], int width, int height, FILE *output) {
    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            fprintf(output, "%c", rand() % 6 + '0');
        }
        fprintf(output, "\n");
    }
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    color_t palette[MAX_COLORS];
    init_color_palette(palette);

    FILE *output = fopen("pixel_art.txt", "w");
    if (!output) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    generate_pixel_art(palette, WIDTH, HEIGHT, output);

    fclose(output);
    printf("Pixel art generated successfully!\n");

    return 0;
}