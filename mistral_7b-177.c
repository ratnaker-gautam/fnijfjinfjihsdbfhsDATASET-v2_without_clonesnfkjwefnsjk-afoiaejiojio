//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} pixel_t;

#define WIDTH 8
#define HEIGHT 8

pixel_t palette[16] = {
    {0, 0, 0}, {255, 0, 0}, {0, 255, 0}, {0, 0, 255},
    {255, 255, 0}, {0, 255, 255}, {255, 0, 255}, {128, 128, 128},
    {192, 0, 192}, {192, 192, 0}, {0, 192, 192}, {128, 0, 128},
    {128, 128, 0}, {0, 128, 128}
};

void generate_pixel_art(pixel_t art[WIDTH][HEIGHT]) {
    for (int x = 0; x < WIDTH; ++x) {
        for (int y = 0; y < HEIGHT; ++y) {
            art[x][y] = palette[y % 4];
        }
    }

    art[3][3] = palette[7];
    art[3][4] = palette[3];
    art[3][5] = palette[7];
    art[4][3] = palette[14];
    art[4][4] = palette[1];
    art[4][5] = palette[14];
    art[5][3] = palette[1];
    art[5][4] = palette[11];
    art[5][5] = palette[1];
}

void print_pixel_art(const pixel_t art[WIDTH][HEIGHT]) {
    for (int x = 0; x < WIDTH; ++x) {
        for (int y = 0; y < HEIGHT; ++y) {
            printf("%d%d ", art[x][y].r, art[x][y].g);
        }
        printf("\n");
    }
}

int main() {
    pixel_t art[WIDTH][HEIGHT];
    generate_pixel_art(art);
    print_pixel_art(art);
    return 0;
}