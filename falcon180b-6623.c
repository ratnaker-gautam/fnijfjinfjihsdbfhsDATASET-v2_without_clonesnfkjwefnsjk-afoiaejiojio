//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_PIXELS 1000000

typedef struct {
    int x, y;
    int r, g, b;
} Pixel;

Pixel pixels[MAX_PIXELS];
int num_pixels = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int r = rand() % 256;
            int g = rand() % 256;
            int b = rand() % 256;
            pixels[num_pixels++] = (Pixel) {i, j, r, g, b};
        }
    }
}

void draw(int x, int y) {
    int r = 0, g = 0, b = 0;
    for (int i = 0; i < num_pixels; i++) {
        Pixel p = pixels[i];
        int dx = p.x - x;
        int dy = p.y - y;
        int dist = dx * dx + dy * dy;
        if (dist < 10000) {
            int weight = 10000 - dist;
            r += p.r * weight;
            g += p.g * weight;
            b += p.b * weight;
        }
    }
    printf("\033[38;2;%d;%d;%dm ", r, g, b);
}

int main() {
    init();
    int x = 0, y = 0;
    while (1) {
        system("clear");
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                draw(i, j);
            }
        }
        printf("\n");
        if (getchar() == 'q') break;
        if (++x == WIDTH) {
            x = 0;
            y++;
            if (y == HEIGHT) y = 0;
        }
    }
    return 0;
}