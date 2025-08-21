//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THRESHOLD 4
#define COLOR_MAP_SIZE 256

typedef struct {
    int x;
    int y;
} Point;

void fractal(int x1, int y1, int x2, int y2, int iterations) {
    if (iterations == 0) {
        return;
    }

    Point p1 = {x1, y1};
    Point p2 = {x2, y2};

    int dx = abs(p2.x - p1.x);
    int dy = abs(p2.y - p1.y);

    if (dx > dy) {
        for (int i = 0; i < dx; i++) {
            int x = p1.x + i;
            int y = p1.y;

            fractal(x, y, p2.x, p2.y, iterations - 1);
        }
    } else {
        for (int i = 0; i < dy; i++) {
            int x = p1.x;
            int y = p1.y + i;

            fractal(x, y, p2.x, p2.y, iterations - 1);
        }
    }
}

int main() {
    srand(time(NULL));

    FILE *fp = fopen("fractal.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not create file.\n");
        exit(1);
    }

    fprintf(fp, "BM");

    int fileSize = 54 + (WIDTH * HEIGHT * 3);
    fseek(fp, fileSize - 2, SEEK_SET);
    int biSize = fileSize;
    fwrite(&biSize, 4, 1, fp);

    fseek(fp, 18, SEEK_SET);
    int biWidth = WIDTH;
    fwrite(&biWidth, 4, 1, fp);

    fseek(fp, 22, SEEK_SET);
    int biHeight = HEIGHT;
    fwrite(&biHeight, 4, 1, fp);

    fseek(fp, 28, SEEK_SET);
    int biPlanes = 1;
    fwrite(&biPlanes, 2, 1, fp);

    fseek(fp, 32, SEEK_SET);
    int biBitCount = 24;
    fwrite(&biBitCount, 4, 1, fp);

    fseek(fp, 42, SEEK_SET);
    int biClrUsed = 0;
    fwrite(&biClrUsed, 4, 1, fp);

    fseek(fp, 54, SEEK_SET);

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int iterations = rand() % MAX_ITERATIONS;
            fractal(x, y, x, y, iterations);
        }
    }

    fclose(fp);

    printf("Fractal generated successfully!\n");

    return 0;
}