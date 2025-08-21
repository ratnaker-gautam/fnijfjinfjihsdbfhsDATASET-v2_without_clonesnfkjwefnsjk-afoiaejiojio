//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 1024

int main()
{
    int x, y, i, j, iter = 0, color = 0;
    double real, imag, mag, angle;
    unsigned int pixel[MAX][MAX];

    // Initialize pixel array
    for(x = 0; x < MAX; x++)
    {
        for(y = 0; y < MAX; y++)
        {
            pixel[x][y] = 0;
        }
    }

    // Set the number of iterations
    iter = 1000;

    // Iterate over the pixels
    for(x = 0; x < MAX; x++)
    {
        for(y = 0; y < MAX; y++)
        {
            real = (x - MAX / 2.0) / MAX;
            imag = (y - MAX / 2.0) / MAX;

            // Calculate the magnitude and angle of the complex number
            mag = sqrt(real * real + imag * imag);
            angle = atan2(imag, real) * 180.0 / M_PI;

            // Set the pixel color based on the number of iterations it took to reach the boundary
            pixel[x][y] = iter - (int)mag;
        }
    }

    // Display the fractal
    for(x = 0; x < MAX; x++)
    {
        for(y = 0; y < MAX; y++)
        {
            printf("%d ", pixel[x][y]);
        }
        printf("\n");
    }

    return 0;
}