//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} Point;

void init() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf(" ");
        }
        printf("\n");
    }
}

void draw(Point *points, int n) {
    for (int i = 0; i < n; ++i) {
        printf("%c", 219 + (points[i].y * 10 + points[i].x) % 256);
    }
    printf("\n");
}

int main() {
    init();
    Point points[100];
    int n = 0;

    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open image file.\n");
        exit(1);
    }

    fseek(fp, 18, SEEK_SET); // skip header
    int width, height;
    fread(&width, 4, 1, fp);
    fread(&height, 4, 1, fp);

    int row_size = (3 * width + 3) & ~3;
    unsigned char *row = malloc(row_size);

    for (int y = 0; y < height; ++y) {
        fread(row, row_size, 1, fp);
        for (int x = 0; x < width; ++x) {
            if (row[x * 3] < 128) { // black
                points[n].x = x * 10;
                points[n].y = y * 10;
                ++n;
            }
        }
    }

    fclose(fp);

    draw(points, n);

    return 0;
}