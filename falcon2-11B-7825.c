//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Function to generate a pixel art image
void generatePixelArt(int width, int height, char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    // Create a grid to hold the pixel art
    int grid[width][height];
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            grid[i][j] = 0;
        }
    }

    // Generate a random color for each pixel
    srand(time(NULL));
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            int r = rand() % 256;
            int g = rand() % 256;
            int b = rand() % 256;
            grid[i][j] = (r << 16) | (g << 8) | b;
        }
    }

    // Write the pixel art to the file
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            fprintf(file, "%06x\n", grid[i][j]);
        }
    }

    fclose(file);
}

int main() {
    int width = 100;
    int height = 100;
    char *filename = "pixel_art.txt";

    generatePixelArt(width, height, filename);

    return 0;
}