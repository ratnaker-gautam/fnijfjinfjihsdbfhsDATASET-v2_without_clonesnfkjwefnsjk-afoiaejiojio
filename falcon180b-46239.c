//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLORS 16

typedef struct {
    int r, g, b;
} Color;

Color colors[MAX_COLORS];
int num_colors;

void init_colors() {
    srand(time(NULL));
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
    num_colors = MAX_COLORS;
}

void generate_pixel_art(char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    int index = 0;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color c = colors[index % num_colors];
            fprintf(fp, "%d %d %d ", c.r, c.g, c.b);
            index++;
        }
    }

    fclose(fp);
}

int main() {
    init_colors();
    char* filename = "pixel_art.png";
    generate_pixel_art(filename);
    printf("Generated pixel art in '%s'\n", filename);
    return 0;
}