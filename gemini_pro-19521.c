//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 1000
#define MAX_BRIGHTNESS 255

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel pixels[WIDTH * HEIGHT];

int main() {
    // Initialize the pixels to black
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i].r = 0;
        pixels[i].g = 0;
        pixels[i].b = 0;
    }

    // Draw a circle in the center of the image
    int radius = 200;
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double dx = x - WIDTH / 2;
            double dy = y - HEIGHT / 2;
            if (dx * dx + dy * dy < radius * radius) {
                pixels[y * WIDTH + x].r = MAX_BRIGHTNESS;
                pixels[y * WIDTH + x].g = MAX_BRIGHTNESS;
                pixels[y * WIDTH + x].b = MAX_BRIGHTNESS;
            }
        }
    }

    // Draw a spiral in the center of the image
    double angle = 0;
    for (int i = 0; i < 1000; i++) {
        int x = WIDTH / 2 + cos(angle) * i;
        int y = HEIGHT / 2 + sin(angle) * i;
        angle += 0.1;
        pixels[y * WIDTH + x].r = MAX_BRIGHTNESS;
        pixels[y * WIDTH + x].g = MAX_BRIGHTNESS;
        pixels[y * WIDTH + x].b = MAX_BRIGHTNESS;
    }

    // Write the image to a file
    FILE *f = fopen("image.ppm", "w");
    fprintf(f, "P3\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_BRIGHTNESS);
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        fprintf(f, "%d %d %d\n", pixels[i].r, pixels[i].g, pixels[i].b);
    }
    fclose(f);

    return 0;
}