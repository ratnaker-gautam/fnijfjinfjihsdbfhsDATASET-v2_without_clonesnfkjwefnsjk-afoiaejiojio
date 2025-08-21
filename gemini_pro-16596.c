//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_COLOR 255

unsigned char image[WIDTH][HEIGHT][3];

void init_image() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j][0] = 0;
            image[i][j][1] = 0;
            image[i][j][2] = 0;
        }
    }
}

void draw_line(int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        image[x1][y1][0] = r;
        image[x1][y1][1] = g;
        image[x1][y1][2] = b;

        if (x1 == x2 && y1 == y2) {
            break;
        }

        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_circle(int x, int y, int radius, unsigned char r, unsigned char g, unsigned char b) {
    int x0 = x - radius;
    int y0 = y - radius;
    int x1 = x + radius;
    int y1 = y + radius;

    for (int i = x0; i <= x1; i++) {
        for (int j = y0; j <= y1; j++) {
            if ((i - x) * (i - x) + (j - y) * (j - y) <= radius * radius) {
                image[i][j][0] = r;
                image[i][j][1] = g;
                image[i][j][2] = b;
            }
        }
    }
}

void draw_rectangle(int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            image[i][j][0] = r;
            image[i][j][1] = g;
            image[i][j][2] = b;
        }
    }
}

void save_image(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not open file %s for writing.\n", filename);
        return;
    }

    fprintf(fp, "P3\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(fp, "%d %d %d ", image[i][j][0], image[i][j][1], image[i][j][2]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    init_image();

    // Draw a peaceful scene with mountains, trees, and a lake.
    draw_rectangle(0, 0, WIDTH - 1, HEIGHT - 1, 0, 255, 0);  // Grass
    draw_rectangle(0, HEIGHT - 100, WIDTH - 1, HEIGHT - 1, 128, 128, 128);  // Ground
    draw_circle(100, 100, 50, 0, 128, 0);  // Sun
    draw_circle(100, 100, 30, 255, 255, 0);  // Sun's glow
    draw_line(100, 100, 200, 200, 128, 128, 128);  // Mountain range
    draw_line(200, 200, 300, 200, 128, 128, 128);  // Mountain range
    draw_line(100, 100, 200, 300, 128, 128, 128);  // Mountain range
    draw_circle(250, 250, 50, 0, 128, 0);  // Tree
    draw_circle(250, 250, 30, 128, 128, 0);  // Tree's leaves
    draw_circle(300, 300, 50, 0, 128, 0);  // Tree
    draw_circle(300, 300, 30, 128, 128, 0);  // Tree's leaves
    draw_rectangle(100, 400, 200, 500, 0, 0, 255);  // Lake

    save_image("peaceful_scene.ppm");

    return 0;
}