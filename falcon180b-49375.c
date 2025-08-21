//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: rigorous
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

void init_color_map(Color* color_map) {
    for (int i = 0; i < MAX_COLORS; i++) {
        color_map[i].r = i;
        color_map[i].g = i;
        color_map[i].b = i;
    }
}

void generate_random_color_map(Color* color_map) {
    srand(time(NULL));
    for (int i = 0; i < MAX_COLORS; i++) {
        color_map[i].r = rand() % 256;
        color_map[i].g = rand() % 256;
        color_map[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, Color* color_map, int* buffer) {
    int index = y * WIDTH + x;
    buffer[index] = color_map[rand() % MAX_COLORS].r;
}

void generate_art(Color* color_map, int* buffer) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            draw_pixel(x, y, color_map, buffer);
        }
    }
}

int main() {
    Color color_map[MAX_COLORS];
    init_color_map(color_map);

    int* buffer = (int*)malloc(WIDTH * HEIGHT * sizeof(int));

    generate_random_color_map(color_map);
    generate_art(color_map, buffer);

    FILE* fp = fopen("art.bmp", "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    fwrite(buffer, WIDTH * HEIGHT * sizeof(int), 1, fp);

    fclose(fp);

    free(buffer);

    return 0;
}