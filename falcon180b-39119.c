//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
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

void draw_pixel(int x, int y, color_t color, char *buffer) {
    int index = y * WIDTH + x;
    buffer[index] = (char) color.r;
    buffer[index + 1] = (char) color.g;
    buffer[index + 2] = (char) color.b;
}

void generate_art(color_t colors[MAX_COLORS], char *buffer) {
    int i, j;
    srand(time(NULL));
    init_colors(colors);

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            draw_pixel(j, i, colors[rand() % MAX_COLORS], buffer);
        }
    }
}

int main() {
    color_t colors[MAX_COLORS];
    char buffer[3 * WIDTH * HEIGHT];

    generate_art(colors, buffer);

    FILE *fp = fopen("art.ppm", "wb");
    if (fp == NULL) {
        printf("Error: Could not create file.\n");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(buffer, sizeof(char), 3 * WIDTH * HEIGHT, fp);

    fclose(fp);

    printf("Art generated and saved to art.ppm.\n");

    return 0;
}