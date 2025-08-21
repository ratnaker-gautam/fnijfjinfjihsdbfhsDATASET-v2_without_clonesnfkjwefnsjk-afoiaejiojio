//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <omp.h>
#include <time.h>

typedef struct
{
    double min_x;
    double max_x;
    double min_y;
    double max_y;
    int width;
    int height;
    int max_iterations;
} FractalConfig;

typedef struct
{
    int iteration_count;
    int color;
} PixelData;

void render_fractal(FractalConfig config, PixelData **pixels)
{
    double dx = (config.max_x - config.min_x) / config.width;
    double dy = (config.max_y - config.min_y) / config.height;

    #pragma omp parallel for
    for (int i = 0; i < config.width; ++i)
    {
        for (int j = 0; j < config.height; ++j)
        {
            double x = config.min_x + i * dx;
            double y = config.min_y + j * dy;

            double complex z = x + y * I;
            double complex c = z;

            int iteration_count = 0;
            while (cabs(z) < 2 && iteration_count < config.max_iterations)
            {
                z = z * z + c;
                iteration_count++;
            }

            pixels[i][j].iteration_count = iteration_count;
            pixels[i][j].color = (iteration_count == config.max_iterations) ? 0 : 255 * iteration_count / config.max_iterations;
        }
    }
}

int main(int argc, char **argv)
{
    FractalConfig config = {
        .min_x = -2.0,
        .max_x = 1.0,
        .min_y = -1.5,
        .max_y = 1.5,
        .width = 1024,
        .height = 768,
        .max_iterations = 256,
    };

    PixelData **pixels = (PixelData **)malloc(config.width * sizeof(PixelData *));
    for (int i = 0; i < config.width; ++i)
    {
        pixels[i] = (PixelData *)malloc(config.height * sizeof(PixelData));
    }

    time_t start = time(NULL);
    render_fractal(config, pixels);
    time_t end = time(NULL);

    printf("Rendered fractal in %ld seconds\n", end - start);

    // Write the fractal to a ppm file
    FILE *file = fopen("fractal.ppm", "w");
    fprintf(file, "P3\n%d %d\n255\n", config.width, config.height);
    for (int i = 0; i < config.width; ++i)
    {
        for (int j = 0; j < config.height; ++j)
        {
            fprintf(file, "%d %d %d ", pixels[i][j].color, pixels[i][j].color, pixels[i][j].color);
        }
        fprintf(file, "\n");
    }
    fclose(file);

    // Free the allocated memory
    for (int i = 0; i < config.width; ++i)
    {
        free(pixels[i]);
    }
    free(pixels);

    return 0;
}