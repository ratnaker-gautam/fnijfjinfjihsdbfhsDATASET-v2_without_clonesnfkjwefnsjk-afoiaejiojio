//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_PIXELS 1000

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
            Pixel p;
            p.x = i;
            p.y = j;
            p.r = rand() % 256;
            p.g = rand() % 256;
            p.b = rand() % 256;
            pixels[num_pixels++] = p;
        }
    }
}

void draw_pixel(int x, int y, int r, int g, int b) {
    Pixel p;
    p.x = x;
    p.y = y;
    p.r = r;
    p.g = g;
    p.b = b;
    pixels[num_pixels++] = p;
}

void clear() {
    num_pixels = 0;
}

void save(char* filename) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < num_pixels; i++) {
        Pixel p = pixels[i];
        fprintf(fp, "%d %d %d\n", p.r, p.g, p.b);
    }
    fclose(fp);
}

int main() {
    init();
    draw_pixel(100, 100, 255, 0, 0);
    draw_pixel(200, 200, 0, 255, 0);
    draw_pixel(300, 300, 0, 0, 255);
    clear();
    save("pixel_art.png");
    return 0;
}