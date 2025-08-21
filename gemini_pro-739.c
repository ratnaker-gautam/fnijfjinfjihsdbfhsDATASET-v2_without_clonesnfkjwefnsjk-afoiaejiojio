//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 1000

unsigned char image[WIDTH * HEIGHT * 3];

void draw_line(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = (dx > dy ? dx : -dy) / 2;
    while (1) {
        image[(y0 * WIDTH + x0) * 3 + 0] = 255;
        image[(y0 * WIDTH + x0) * 3 + 1] = 255;
        image[(y0 * WIDTH + x0) * 3 + 2] = 255;
        if (x0 == x1 && y0 == y1)
            break;
        int e2 = err;
        if (e2 > -dx) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dy) {
            err += dx;
            y0 += sy;
        }
    }
}

void draw_circle(int x0, int y0, int radius) {
    int x = 0, y = radius;
    int dp = 1 - radius;
    while (x <= y) {
        image[(y0 + y) * WIDTH + (x0 + x)] = 255; 
        image[(y0 - y) * WIDTH + (x0 + x)] = 255; 
        image[(y0 - y) * WIDTH + (x0 - x)] = 255; 
        image[(y0 + y) * WIDTH + (x0 - x)] = 255; 
        image[(y0 + x) * WIDTH + (x0 + y)] = 255; 
        image[(y0 + x) * WIDTH + (x0 - y)] = 255; 
        image[(y0 - x) * WIDTH + (x0 + y)] = 255; 
        image[(y0 - x) * WIDTH + (x0 - y)] = 255; 
        if (dp < 0)
            dp += 2 * x + 3;
        else {
            dp += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

int main() {
    // Lava Lamp
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        double noise = 0.5 * (1 + sin(i * 0.001));
        image[i * 3 + 0] = fmax(0, fmin(255, noise * 255));
        image[i * 3 + 1] = fmax(0, fmin(255, noise * 128));
        image[i * 3 + 2] = fmax(0, fmin(255, noise * 64));
    }

    // Draw concentric circles
    for (int i = 0; i < 10; i++) {
        int radius = 100 + i * 50;
        draw_circle(WIDTH / 2, HEIGHT / 2, radius);
    }

    // Draw a diagonal line
    draw_line(0, 0, WIDTH, HEIGHT);

    // Save the image to a file
    FILE *fp = fopen("image.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    return 0;
}