//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Function to generate a Mandelbrot set
void mandelbrot_set() {
    int x = 0, y = 0;
    int maxIterations = 1000;
    double c = 0.7; // complex constant
    double width = 0;
    double height = 0;
    int imageWidth = 800;
    int imageHeight = 800;
    int *image = (int*) malloc(imageWidth * imageHeight * sizeof(int));

    // Iterate over the image to generate the Mandelbrot set
    for (y = 0; y < imageHeight; y++) {
        for (x = 0; x < imageWidth; x++) {
            double xc = (double) x / (double) imageWidth - c;
            double yc = (double) y / (double) imageHeight - c;
            double z = 0;
            int iter = 0;
            while (z * z + c * z <= 4 && iter < maxIterations) {
                z = z * z + c * z;
                iter++;
            }
            image[y * imageWidth + x] = iter;
        }
    }

    // Display the Mandelbrot set as an image
    printf("Mandelbrot set image:\n");
    for (y = 0; y < imageHeight; y++) {
        for (x = 0; x < imageWidth; x++) {
            if (image[y * imageWidth + x] < maxIterations)
                printf(" ");
            else
                printf("#");
        }
        printf("\n");
    }
    printf("\n");

    // Free the allocated memory
    free(image);
}

int main() {
    mandelbrot_set();
    return 0;
}