//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: ephemeral
// C Pixel Art Generator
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
    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    num_colors = MAX_COLORS;
}

void generate_art(char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    int* pixels = malloc(WIDTH * HEIGHT * sizeof(int));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = rand() % num_colors;
            pixels[y * WIDTH + x] = color_index;
        }
    }

    fwrite(pixels, sizeof(int), WIDTH * HEIGHT, fp);

    free(pixels);
    fclose(fp);
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s <output_file> <num_colors>\n", argv[0]);
        return 1;
    }

    init_palette();
    num_colors = atoi(argv[2]);

    generate_art(argv[1]);

    return 0;
}