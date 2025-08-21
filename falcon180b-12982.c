//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} color_t;

int main() {
    srand(time(NULL));

    color_t colors[MAX_COLORS];
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }

    int image[HEIGHT][WIDTH];
    memset(image, 0, sizeof(image));

    int num_colors = 0;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int dist = sqrt(pow(x - WIDTH / 2, 2) + pow(y - HEIGHT / 2, 2));
            int color_index = dist % MAX_COLORS;

            if (num_colors == MAX_COLORS) break;

            colors[color_index].r = rand() % 256;
            colors[color_index].g = rand() % 256;
            colors[color_index].b = rand() % 256;

            image[y][x] = color_index;
            num_colors++;
        }
    }

    FILE *fp = fopen("image.bmp", "wb");
    if (!fp) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    fwrite(&num_colors, sizeof(int), 1, fp);

    for (int i = 0; i < num_colors; i++) {
        fwrite(&colors[i].b, sizeof(int), 1, fp);
        fwrite(&colors[i].g, sizeof(int), 1, fp);
        fwrite(&colors[i].r, sizeof(int), 1, fp);
    }

    for (int y = HEIGHT - 1; y >= 0; y--) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = image[y][x];

            fwrite(&color_index, sizeof(int), 1, fp);
        }
    }

    fclose(fp);

    return 0;
}