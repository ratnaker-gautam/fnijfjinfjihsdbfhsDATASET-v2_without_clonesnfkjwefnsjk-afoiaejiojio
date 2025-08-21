//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define MAX_WIDTH 800
#define MAX_HEIGHT 600

int main()
{
    int width, height, max_iterations;
    double xmin, xmax, ymin, ymax;
    int i, j, k, iterations;
    double zx, zy, c, temp;
    double **matrix;

    printf("Enter image width: ");
    scanf("%d", &width);
    printf("Enter image height: ");
    scanf("%d", &height);
    printf("Enter maximum iterations: ");
    scanf("%d", &max_iterations);

    // Generate fractal image
    matrix = (double **)malloc(height * sizeof(double *));
    for (i = 0; i < height; i++)
    {
        matrix[i] = (double *)malloc(width * sizeof(double));
    }

    xmin = -2.0;
    xmax = 1.0;
    ymin = -1.5;
    ymax = 1.5;

    for (i = 0; i < height; i++)
    {
        for (j = 0; j < width; j++)
        {
            zx = (j * (xmax - xmin)) / (width - 1) + xmin;
            zy = (i * (ymax - ymin)) / (height - 1) + ymin;

            c = zx + zy * 1i;

            iterations = 0;
            while (iterations < max_iterations && cabs(c) <= 2.0)
            {
                temp = cabs(c) * cabs(c) + cimag(c);
                c = c * c + c;
                iterations++;
            }

            matrix[i][j] = iterations % 8;
        }
    }

    // Save fractal image
    FILE *fp;
    fp = fopen("fractal.pgm", "wb");

    fprintf(fp, "P5\n%d %d\n%d\n", width, height, 255);

    for (i = 0; i < height; i++)
    {
        for (j = 0; j < width; j++)
        {
            fprintf(fp, "%d ", matrix[i][j]);
        }
    }

    fclose(fp);

    for (i = 0; i < height; i++)
    {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}