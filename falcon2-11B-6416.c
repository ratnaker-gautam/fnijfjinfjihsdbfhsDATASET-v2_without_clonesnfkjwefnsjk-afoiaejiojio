//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    // Define colors
    int color[3] = {0};
    int color2[3] = {0};

    // Generate random colors
    srand(time(NULL));
    for (int i = 0; i < 3; i++) {
        color[i] = rand() % 256;
        color2[i] = rand() % 256;
    }

    // Create pixel grid
    int grid[100][100];
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            grid[i][j] = rand() % 256;
        }
    }

    // Generate surrealist pixel art
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            // Calculate Gaussian blur
            double x = (double)j / 99.0;
            double y = (double)i / 99.0;
            double dx = (double)(j + 1) / 99.0 - x;
            double dy = (double)(i + 1) / 99.0 - y;
            double r2 = dx * dx + dy * dy;
            double f = exp(-r2 / 2.0);
            double g = x * dx + y * dy;
            double h = sqrt(1.0 - g * g);
            double p = (1.0 - f) / (2.0 * M_PI * h * h);
            double q = f / (2.0 * M_PI * h * h);
            double r = p + q;

            // Set pixel color
            color[0] = grid[i][j];
            color[1] = color[0] * r + color2[0] * q;
            color[2] = color[0] * p + color2[0] * r;
            grid[i][j] = color[0];
        }
    }

    // Print pixel grid
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%3d", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}