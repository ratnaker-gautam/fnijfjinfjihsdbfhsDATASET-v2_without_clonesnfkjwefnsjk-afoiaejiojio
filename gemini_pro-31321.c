//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    double r;
    double g;
    double b;
} Color;

Color colors[] = {
    {1.0, 0.0, 0.0}, // Red
    {0.0, 1.0, 0.0}, // Green
    {0.0, 0.0, 1.0}, // Blue
    {1.0, 1.0, 0.0}, // Yellow
    {0.0, 1.0, 1.0}, // Cyan
    {1.0, 0.0, 1.0}, // Magenta
    {1.0, 1.0, 1.0}, // White
    {0.0, 0.0, 0.0}  // Black
};

int main() {
    // Create a new image
    unsigned char image[WIDTH][HEIGHT][3];

    // Set the background color to white
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[x][y][0] = 255;
            image[x][y][1] = 255;
            image[x][y][2] = 255;
        }
    }

    // Generate random data
    double data[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            data[x][y] = (double)rand() / RAND_MAX;
        }
    }

    // Normalize the data
    double min = data[0][0];
    double max = data[0][0];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (data[x][y] < min) {
                min = data[x][y];
            }
            if (data[x][y] > max) {
                max = data[x][y];
            }
        }
    }
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            data[x][y] = (data[x][y] - min) / (max - min);
        }
    }

    // Map the data to colors
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double value = data[x][y];
            int index = (int)(value * (sizeof(colors) / sizeof(Color)));
            Color color = colors[index];
            image[x][y][0] = (unsigned char)(color.r * 255);
            image[x][y][1] = (unsigned char)(color.g * 255);
            image[x][y][2] = (unsigned char)(color.b * 255);
        }
    }

    // Save the image to a file
    FILE *fp = fopen("image.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(fp, "%d %d %d\n", image[x][y][0], image[x][y][1], image[x][y][2]);
        }
    }
    fclose(fp);

    return 0;
}