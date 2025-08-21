//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_COLORS 16

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color colors[MAX_COLORS] = {
    {0, 0, 0},
    {255, 0, 0},
    {0, 255, 0},
    {0, 0, 255},
    {255, 255, 0},
    {255, 0, 255},
    {0, 255, 255},
    {255, 127, 0},
    {255, 0, 127},
    {0, 127, 255},
    {127, 0, 255},
    {255, 255, 255},
    {0, 255, 127},
    {255, 0, 255},
    {0, 127, 0},
    {255, 0, 0}
};

int main() {
    srand(time(NULL));

    int image[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            image[y][x] = rand() % MAX_COLORS;
        }
    }

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%c", 219 + image[y][x]);
        }
        printf("\n");
    }

    return 0;
}