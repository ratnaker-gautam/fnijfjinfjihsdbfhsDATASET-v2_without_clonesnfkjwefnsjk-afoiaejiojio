//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 640
#define HEIGHT 480

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel canvas[WIDTH][HEIGHT];

char *palette[] = {
    "#FF0000", // Red
    "#00FF00", // Green
    "#0000FF", // Blue
    "#FFFF00", // Yellow
    "#FF00FF", // Magenta
    "#00FFFF", // Cyan
    "#FFFFFF", // White
    "#000000", // Black
};

void heart(int x, int y, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if ((i - size / 2) * (i - size / 2) + (j - size / 2) * (j - size / 2) <= size * size / 4)
                canvas[x + i][y + j].r = 255;
        }
    }
}

int main() {
    // Initialize the canvas
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            canvas[i][j].r = 255;
            canvas[i][j].g = 255;
            canvas[i][j].b = 255;
        }
    }

    // Draw a heart in the center of the canvas
    heart(WIDTH / 2 - 32, HEIGHT / 2 - 32, 64);

    // Write the canvas to a PPM file
    FILE *fp = fopen("heart.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(fp, "%d %d %d ", canvas[i][j].r, canvas[i][j].g, canvas[i][j].b);
        }
    }
    fclose(fp);

    return 0;
}