//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: optimized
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

void generate_image(char* filename) {
    FILE* fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: Could not create file '%s'\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = rand() % num_colors;
            Color c = palette[color_index];

            fprintf(fp, "%d %d %d ", c.r, c.g, c.b);
        }
    }

    fclose(fp);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <output_file>\n", argv[0]);
        exit(1);
    }

    char* output_file = argv[1];
    init_palette();
    generate_image(output_file);

    printf("Image generated successfully in '%s'\n", output_file);

    return 0;
}