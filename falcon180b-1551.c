//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int width, height, max_iterations;
    double x_min, x_max, y_min, y_max;
    char filename[100];

    // Get user input for fractal parameters
    printf("Enter the width of the image: ");
    scanf("%d", &width);
    printf("Enter the height of the image: ");
    scanf("%d", &height);
    printf("Enter the maximum number of iterations: ");
    scanf("%d", &max_iterations);
    printf("Enter the minimum x value: ");
    scanf("%lf", &x_min);
    printf("Enter the maximum x value: ");
    scanf("%lf", &x_max);
    printf("Enter the minimum y value: ");
    scanf("%lf", &y_min);
    printf("Enter the maximum y value: ");
    scanf("%lf", &y_max);
    printf("Enter the filename for the fractal image: ");
    scanf("%s", filename);

    // Calculate the step size for x and y values
    double x_step = (x_max - x_min) / width;
    double y_step = (y_max - y_min) / height;

    // Create an array to store the fractal values
    int fractal[height][width];

    // Generate the fractal values
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            double x = x_min + j * x_step;
            double y = y_min + i * y_step;
            int iterations = 0;

            while (iterations < max_iterations && pow(x, 2) + pow(y, 2) < 4) {
                double new_x = x * x - y * 2 + x_min;
                double new_y = 2 * x * y + y_min;
                x = new_x;
                y = new_y;
                iterations++;
            }

            fractal[i][j] = iterations;
        }
    }

    // Save the fractal image to a file
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            fprintf(fp, "%d ", fractal[i][j]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);

    return 0;
}