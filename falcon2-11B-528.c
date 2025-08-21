//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Function to generate random pixel art
void generatePixelArt(int width, int height, int depth) {
    // Seed random number generator
    srand(time(NULL));

    // Create output file
    FILE *output = fopen("output.txt", "w");

    // Create output header
    fprintf(output, "%d %d %d\n", width, height, depth);

    // Generate pixel art
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            for (int z = 0; z < depth; z++) {
                // Generate random RGB values
                int r = rand() % 256;
                int g = rand() % 256;
                int b = rand() % 256;

                // Write RGB values to output file
                fprintf(output, "%d %d %d ", r, g, b);

                // Check if pixel is the last one in row
                if (x == width - 1) {
                    // Add newline character to output
                    fprintf(output, "\n");
                } else {
                    // Add space character to output
                    fprintf(output, " ");
                }
            }
        }
    }

    // Close output file
    fclose(output);

    // Print success message
    printf("Pixel art generated successfully!\n");
}

int main() {
    // Set program parameters
    int width = 100;
    int height = 100;
    int depth = 3;

    // Generate pixel art
    generatePixelArt(width, height, depth);

    return 0;
}