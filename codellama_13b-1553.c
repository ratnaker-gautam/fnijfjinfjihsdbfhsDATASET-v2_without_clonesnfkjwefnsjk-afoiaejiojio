//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct fractal_config {
    int width;
    int height;
    int max_iterations;
    int num_colors;
    float zoom_factor;
    float x_offset;
    float y_offset;
};

struct pixel {
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

void generate_fractal(struct fractal_config config, struct pixel *image) {
    // Iterate over the image pixels
    for (int i = 0; i < config.width * config.height; i++) {
        // Calculate the coordinates of the current pixel
        float x = (i % config.width) / (float) config.width;
        float y = (i / config.width) / (float) config.height;

        // Transform the coordinates using the zoom factor and offset
        x = x * config.zoom_factor + config.x_offset;
        y = y * config.zoom_factor + config.y_offset;

        // Calculate the color of the current pixel
        int color = 0;
        for (int iteration = 0; iteration < config.max_iterations; iteration++) {
            // Calculate the next iteration of the Mandelbrot set
            float x_new = x * x - y * y + x;
            float y_new = 2 * x * y + y;

            // Check if the point is in the Mandelbrot set
            if (x_new * x_new + y_new * y_new > 4) {
                color = iteration;
                break;
            }

            // Update the coordinates for the next iteration
            x = x_new;
            y = y_new;
        }

        // Set the color of the current pixel
        image[i].r = (color % config.num_colors) * 255 / (config.num_colors - 1);
        image[i].g = (color % (config.num_colors / 2)) * 255 / (config.num_colors / 2 - 1);
        image[i].b = (color % (config.num_colors / 4)) * 255 / (config.num_colors / 4 - 1);
    }
}

int main() {
    // Set up the fractal configuration
    struct fractal_config config = {
        .width = 800,
        .height = 600,
        .max_iterations = 100,
        .num_colors = 256,
        .zoom_factor = 2,
        .x_offset = -0.5,
        .y_offset = 0
    };

    // Allocate memory for the image
    struct pixel *image = malloc(config.width * config.height * sizeof(struct pixel));

    // Generate the fractal
    generate_fractal(config, image);

    // Save the image to a file
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", config.width, config.height);
    for (int i = 0; i < config.width * config.height; i++) {
        fputc(image[i].r, fp);
        fputc(image[i].g, fp);
        fputc(image[i].b, fp);
    }
    fclose(fp);

    // Free the memory allocated for the image
    free(image);

    return 0;
}