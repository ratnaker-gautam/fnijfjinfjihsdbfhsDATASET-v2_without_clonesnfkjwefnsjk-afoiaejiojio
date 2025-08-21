//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

unsigned char image[WIDTH][HEIGHT][3];

void draw_line(int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = (dx>dy ? dx : -dy)/2, e2;

    for(;;){
        image[x0][y0][0] = r;
        image[x0][y0][1] = g;
        image[x0][y0][2] = b;
        if (x0 == x1 && y0 == y1) break;
        e2 = err;
        if (e2 > -dx) { err -= dy; x0 += sx; }
        if (e2 < dy) { err += dx; y0 += sy; }
    }
}

void draw_circle(int x0, int y0, int radius, unsigned char r, unsigned char g, unsigned char b) {
    int x = radius, y = 0;
    int err = 0;

    while (x >= y) {
        image[x0 + x][y0 + y][0] = r;
        image[x0 + x][y0 + y][1] = g;
        image[x0 + x][y0 + y][2] = b;
        image[x0 + y][y0 + x][0] = r;
        image[x0 + y][y0 + x][1] = g;
        image[x0 + y][y0 + x][2] = b;
        image[x0 - y][y0 + x][0] = r;
        image[x0 - y][y0 + x][1] = g;
        image[x0 - y][y0 + x][2] = b;
        image[x0 - x][y0 + y][0] = r;
        image[x0 - x][y0 + y][1] = g;
        image[x0 - x][y0 + y][2] = b;
        image[x0 - x][y0 - y][0] = r;
        image[x0 - x][y0 - y][1] = g;
        image[x0 - x][y0 - y][2] = b;
        image[x0 - y][y0 - x][0] = r;
        image[x0 - y][y0 - x][1] = g;
        image[x0 - y][y0 - x][2] = b;
        image[x0 + y][y0 - x][0] = r;
        image[x0 + y][y0 - x][1] = g;
        image[x0 + y][y0 - x][2] = b;
        image[x0 + x][y0 - y][0] = r;
        image[x0 + x][y0 - y][1] = g;
        image[x0 + x][y0 - y][2] = b;

        y++;
        err += 1 + 2*y;
        if (2*(err - x) + 1 > 0) {
            x--;
            err -= 1 + 2*x;
        }
    }
}

int main() {
    // Create a new image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j][0] = 0;
            image[i][j][1] = 0;
            image[i][j][2] = 0;
        }
    }

    // Draw a line
    draw_line(0, 0, WIDTH-1, HEIGHT-1, 255, 0, 0);

    // Draw a circle
    draw_circle(WIDTH/2, HEIGHT/2, 100, 0, 255, 0);

    // Save the image to a file
    FILE *file = fopen("image.ppm", "wb");
    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, sizeof(image), 1, file);
    fclose(file);

    return 0;
}