//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 1000

int main()
{
    // Create a file to store the fractal
    FILE *fp = fopen("fractal.txt", "w");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Initialize the fractal array
    double fractal[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fractal[i][j] = 0.0;
        }
    }

    // Calculate the fractal
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            double x = (double)i / WIDTH * 4.0 - 2.0;
            double y = (double)j / HEIGHT * 4.0 - 2.0;
            double c_real = -0.7;
            double c_imag = 0.27015;
            int iteration = 0;
            while (x * x + y * y < 4.0 && iteration < 1000) {
                double x_temp = x * x - y * y + c_real;
                y = 2.0 * x * y + c_imag;
                x = x_temp;
                iteration++;
            }
            fractal[i][j] = (double)iteration / 1000.0;
        }
    }

    // Write the fractal to the file
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(fp, "%f ", fractal[i][j]);
        }
        fprintf(fp, "\n");
    }

    // Close the file
    fclose(fp);

    return 0;
}