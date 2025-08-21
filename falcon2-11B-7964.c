//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void create_pixel_art(char *filename, int width, int height, int color) {
    // Open file for writing
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }

    // Create header for the file
    fprintf(fp, "P5\n%d %d\n255\n", width, height);

    // Iterate over each pixel
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Set pixel color
            if (color == 0) {
                fprintf(fp, "0 0 0\n"); // Black
            } else if (color == 1) {
                fprintf(fp, "255 255 255\n"); // White
            } else if (color == 2) {
                fprintf(fp, "0 255 0\n"); // Red
            } else if (color == 3) {
                fprintf(fp, "255 0 0\n"); // Green
            } else if (color == 4) {
                fprintf(fp, "0 0 255\n"); // Blue
            } else if (color == 5) {
                fprintf(fp, "255 128 0\n"); // Yellow
            } else if (color == 6) {
                fprintf(fp, "128 0 128\n"); // Magenta
            } else if (color == 7) {
                fprintf(fp, "0 255 255\n"); // Cyan
            } else {
                fprintf(fp, "255 0 255\n"); // Purple
            }
        }
    }

    // Close file
    fclose(fp);
    printf("Pixel art generated successfully\n");
}

int main() {
    create_pixel_art("output.ppm", 400, 300, 5); // Red color
    return 0;
}