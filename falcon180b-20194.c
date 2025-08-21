//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define NUM_COLORS 16
#define NUM_PIXELS WIDTH * HEIGHT

typedef struct {
    int r;
    int g;
    int b;
} pixel_t;

pixel_t palette[NUM_COLORS] = {
    {0, 0, 0}, {0, 0, 128}, {0, 128, 0}, {0, 128, 128},
    {128, 0, 0}, {128, 0, 128}, {128, 128, 0}, {128, 128, 128},
    {192, 0, 0}, {192, 0, 128}, {192, 128, 0}, {192, 128, 128},
    {255, 0, 0}, {255, 0, 128}, {255, 128, 0}, {255, 128, 128}
};

pixel_t pixels[NUM_PIXELS];

void generate_pixels() {
    srand(time(NULL));

    for (int i = 0; i < NUM_PIXELS; i++) {
        int color_index = rand() % NUM_COLORS;
        pixels[i].r = palette[color_index].r;
        pixels[i].g = palette[color_index].g;
        pixels[i].b = palette[color_index].b;
    }
}

void print_pixels() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int index = i * WIDTH + j;
            printf("%6d ", pixels[index].r);
        }
        printf("\n");
    }
}

int main() {
    generate_pixels();
    print_pixels();

    return 0;
}