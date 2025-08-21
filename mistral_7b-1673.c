//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 64
#define PALETTE_SIZE 4

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[PALETTE_SIZE] = {
    {255, 0, 0},
    {0, 255, 0},
    {0, 0, 255},
    {128, 128, 128}
};

void generate_pixel(int *image, int x, int y) {
    int color_index = rand() % PALETTE_SIZE;
    image[y * WIDTH + x] = color_index * PALETTE_SIZE;
}

void generate_image(int *image) {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 10 < 5) { // 50% chance of generating a colored pixel
                generate_pixel(image, x, y);
            }
        }
    }
}

int main() {
    int image[WIDTH * HEIGHT];
    generate_image(image);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color color = palette[image[y * WIDTH + x] / PALETTE_SIZE];
            printf("\033[48;2;%d;%d;%dm%d;", color.r, color.g, color.b, image[y * WIDTH + x]);
        }
        printf("\n");
    }

    return 0;
}