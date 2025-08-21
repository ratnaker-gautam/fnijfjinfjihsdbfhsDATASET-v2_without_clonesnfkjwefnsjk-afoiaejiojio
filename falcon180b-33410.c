//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100
#define BLACK 0
#define WHITE 1
#define GRAY 2

int image[HEIGHT][WIDTH];

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = WHITE;
        }
    }
}

void draw(int x, int y, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        image[y][x] = color;
    }
}

void save(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not save image.\n");
        exit(1);
    }
    fwrite(image, sizeof(int), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void load(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: could not load image.\n");
        exit(1);
    }
    fread(image, sizeof(int), WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main() {
    init();
    int x, y, color;
    while (1) {
        printf("Enter command (x y color): ");
        scanf("%d %d %d", &x, &y, &color);
        draw(x, y, color);
    }
    return 0;
}