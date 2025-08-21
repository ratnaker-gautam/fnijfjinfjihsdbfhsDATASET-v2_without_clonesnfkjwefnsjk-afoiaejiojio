//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLOR 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLOR];
int num_colors;

void init_palette() {
    num_colors = 0;
    for (int i = 0; i < MAX_COLOR; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
        num_colors++;
    }
}

void generate_art() {
    int art[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            art[y][x] = rand() % num_colors;
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", art[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_palette();
    generate_art();

    return 0;
}