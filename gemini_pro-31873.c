//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the canvas dimensions
#define WIDTH 512
#define HEIGHT 512

// Define the number of frames
#define FRAMES 100

// Define the shape shifting function
void shape_shift(int frame, int x, int y, int *r, int *g, int *b) {
    // Calculate the distance from the center of the canvas
    float distance = sqrt(pow(x - WIDTH / 2, 2) + pow(y - HEIGHT / 2, 2));

    // Calculate the angle from the center of the canvas
    float angle = atan2(y - HEIGHT / 2, x - WIDTH / 2);

    // Calculate the shape shifting effect
    float effect = sin(distance / 100.0 * frame) * cos(angle / 10.0 * frame);

    // Apply the shape shifting effect to the RGB values
    *r = (int)(255.0 * effect);
    *g = (int)(255.0 * effect);
    *b = (int)(255.0 * effect);
}

// Main function
int main() {
    // Create a file to store the pixel art
    FILE *file = fopen("pixel_art.ppm", "wb");

    // Write the header to the file
    fprintf(file, "P3\n");
    fprintf(file, "%d %d\n", WIDTH, HEIGHT);
    fprintf(file, "255\n");

    // Iterate over each frame
    for (int frame = 0; frame < FRAMES; frame++) {
        // Iterate over each pixel in the canvas
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                // Calculate the RGB values for the pixel
                int r, g, b;
                shape_shift(frame, x, y, &r, &g, &b);

                // Write the RGB values to the file
                fprintf(file, "%d %d %d ", r, g, b);
            }
        }
    }

    // Close the file
    fclose(file);

    return 0;
}