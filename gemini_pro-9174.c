//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    // Create a 2D array to store the pixel values
    int pixels[WIDTH][HEIGHT];

    // Initialize the pixels to 0 (black)
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            pixels[i][j] = 0;
        }
    }

    // Draw a surprised face
    for (int i = 20; i < 80; i++) {
        for (int j = 20; j < 80; j++) {
            if ((i >= 30 && i <= 70) && (j >= 30 && j <= 70)) {
                pixels[i][j] = 255;  // White
            }
        }
    }

    for (int i = 35; i < 65; i++) {
        for (int j = 35; j < 65; j++) {
            if ((i >= 40 && i <= 60) && (j >= 40 && j <= 60)) {
                pixels[i][j] = 0;  // Black
            }
        }
    }

    // Draw the eyes
    for (int i = 40; i < 60; i++) {
        for (int j = 40; j < 60; j++) {
            if ((i >= 45 && i <= 55) && (j >= 45 && j <= 55)) {
                pixels[i][j] = 0;  // Black
            }
        }
    }

    // Draw the mouth
    for (int i = 35; i < 65; i++) {
        for (int j = 35; j < 65; j++) {
            if ((i >= 40 && i <= 60) && (j >= 50 && j <= 60)) {
                pixels[i][j] = 0;  // Black
            }
        }
    }

    // Write the pixel values to a file
    FILE *fp = fopen("surprised.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(fp, "%d %d %d ", pixels[i][j], pixels[i][j], pixels[i][j]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);

    return 0;
}