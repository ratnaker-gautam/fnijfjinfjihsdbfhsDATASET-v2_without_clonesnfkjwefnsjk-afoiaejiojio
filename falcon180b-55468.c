//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

void init_color_map(Color* color_map) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        color_map[i].r = i;
        color_map[i].g = i;
        color_map[i].b = i;
    }
}

void generate_random_colors(Color* color_map) {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        color_map[i].r = rand() % 256;
        color_map[i].g = rand() % 256;
        color_map[i].b = rand() % 256;
    }
}

void print_color_map(Color* color_map) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        printf("%d: %d %d %d\n", i, color_map[i].r, color_map[i].g, color_map[i].b);
    }
}

void generate_pixel_art(Color* color_map, int width, int height, char* output_file) {
    FILE* fp = fopen(output_file, "wb");
    if (fp == NULL) {
        printf("Error: Failed to open output file.\n");
        exit(1);
    }

    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            int color_index = rand() % MAX_COLORS;
            fprintf(fp, "%c", color_map[color_index].r);
            fprintf(fp, "%c", color_map[color_index].g);
            fprintf(fp, "%c", color_map[color_index].b);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main() {
    Color color_map[MAX_COLORS];
    init_color_map(color_map);
    generate_random_colors(color_map);
    print_color_map(color_map);

    char output_file[100] = "pixel_art.txt";
    generate_pixel_art(color_map, WIDTH, HEIGHT, output_file);

    printf("Pixel art generated and saved to %s.\n", output_file);

    return 0;
}