//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct {
    unsigned char r, g, b, a;
} Color;

Color palette[] = {
    {0, 0, 0, 255},
    {255, 255, 255, 255},
    {255, 0, 0, 255},
    {0, 255, 0, 255},
    {0, 0, 255, 255},
    {255, 255, 0, 255},
    {0, 255, 255, 255},
    {255, 0, 255, 255}
};

void save_ppm(unsigned char *pixels, int width, int height, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);
    for (int i = 0; i < width * height; i++) {
        fprintf(fp, "%d %d %d\n", pixels[i * 3], pixels[i * 3 + 1], pixels[i * 3 + 2]);
    }
    fclose(fp);
}

int main() {
    srand(time(NULL));

    unsigned char pixels[WIDTH * HEIGHT * 3];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = rand() % 8;
            Color color = palette[index];
            pixels[(y * WIDTH + x) * 3] = color.r;
            pixels[(y * WIDTH + x) * 3 + 1] = color.g;
            pixels[(y * WIDTH + x) * 3 + 2] = color.b;
        }
    }

    save_ppm(pixels, WIDTH, HEIGHT, "output.ppm");

    return 0;
}