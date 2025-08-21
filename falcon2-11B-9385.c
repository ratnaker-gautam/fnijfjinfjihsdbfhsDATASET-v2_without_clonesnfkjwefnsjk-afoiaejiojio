//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Set image size
    int width = 800;
    int height = 600;

    // Create array to hold image data
    int image[height][width];

    // Loop through each pixel in the image
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            // Initialize variables for the Mandelbrot set
            double x = (double)j / width;
            double y = (double)i / height;
            double c = 0;
            int count = 0;

            // Iterate over the Mandelbrot set
            for (int k = 0; k < 1000; k++) {
                double temp = 2 * c * c - x;
                c = temp + y;
                if (c * c > 4) {
                    break;
                }
                count++;
            }

            // Determine if the pixel belongs to the set
            if (count == 1000) {
                image[i][j] = 0;
            } else {
                image[i][j] = 255;
            }
        }
    }

    // Display the image
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}