//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} color_t;

void init_color_map(color_t colors[]) {
    int i;

    for (i = 0; i < MAX_COLORS; i++) {
        colors[i].r = i;
        colors[i].g = i;
        colors[i].b = i;
    }
}

void draw_pixel(int x, int y, color_t color, char* buffer) {
    int offset = y * WIDTH + x;

    buffer[offset * 3] = color.r;
    buffer[offset * 3 + 1] = color.g;
    buffer[offset * 3 + 2] = color.b;
}

void generate_art(char* filename, color_t colors[], int num_colors) {
    FILE* fp;
    char buffer[WIDTH * HEIGHT * 3];
    int i, j, k;

    fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Could not open file '%s' for writing.\n", filename);
        exit(1);
    }

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            k = rand() % num_colors;
            draw_pixel(j, i, colors[k], buffer);
        }
    }

    fwrite(buffer, 1, WIDTH * HEIGHT * 3, fp);

    fclose(fp);
}

int main() {
    color_t colors[MAX_COLORS];
    init_color_map(colors);

    char filename[100];
    printf("Enter filename: ");
    scanf("%s", filename);

    generate_art(filename, colors, MAX_COLORS);

    printf("Art generated successfully!\n");

    return 0;
}