//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 256

int main() {
    srand(time(NULL));
    int pixels[WIDTH][HEIGHT];
    int colors[MAX_COLOR];
    int num_colors = 0;

    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            int r = rand() % 256;
            int g = rand() % 256;
            int b = rand() % 256;
            pixels[i][j] = (r << 16) | (g << 8) | b;
        }
    }

    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            int r = (pixels[i][j] >> 16) & 0xff;
            int g = (pixels[i][j] >> 8) & 0xff;
            int b = pixels[i][j] & 0xff;

            if (num_colors >= MAX_COLOR) {
                break;
            }

            int color_index = num_colors++;
            colors[color_index] = (r << 16) | (g << 8) | b;
        }
    }

    FILE *fp = fopen("pixels.bin", "wb");
    if (fp == NULL) {
        printf("Error: could not open file\n");
        return 1;
    }

    fwrite(pixels, sizeof(int), WIDTH * HEIGHT, fp);
    fclose(fp);

    fp = fopen("colors.bin", "wb");
    if (fp == NULL) {
        printf("Error: could not open file\n");
        return 1;
    }

    fwrite(colors, sizeof(int), num_colors, fp);
    fclose(fp);

    return 0;
}