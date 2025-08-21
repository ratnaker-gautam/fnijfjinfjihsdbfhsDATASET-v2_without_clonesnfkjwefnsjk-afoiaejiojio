//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <complex.h>
#include <fftw3.h>

#define WIDTH 1024
#define HEIGHT 1024

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image> <output text>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *infile = fopen(argv[1], "rb");
    if (!infile) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    FILE *outfile = fopen(argv[2], "w");
    if (!outfile) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Read the image data from the input file
    uint8_t *image = malloc(WIDTH * HEIGHT);
    if (!image) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    fread(image, 1, WIDTH * HEIGHT, infile);
    fclose(infile);

    // Create an FFTW plan for the forward transform
    fftw_plan plan = fftw_plan_dft_2d(WIDTH, HEIGHT, image,
                                   (fftw_complex *)image, FFTW_FORWARD, FFTW_ESTIMATE);

    // Execute the forward transform
    fftw_execute(plan);

    // Convert the complex-valued FFT output to real-valued magnitude
    double *magnitude = malloc(WIDTH * HEIGHT);
    if (!magnitude) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        magnitude[i] = sqrt(creal(image[i]) * creal(image[i]) +
                             cimag(image[i]) * cimag(image[i]));
    }

    // Find the maximum and minimum values of the magnitude
    double max_magnitude = 0.0;
    double min_magnitude = 1e308;
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (magnitude[i] > max_magnitude) {
            max_magnitude = magnitude[i];
        }
        if (magnitude[i] < min_magnitude) {
            min_magnitude = magnitude[i];
        }
    }

    // Scale the magnitude values to the range [0, 255]
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        magnitude[i] = (magnitude[i] - min_magnitude) /
                       (max_magnitude - min_magnitude) * 255;
    }

    // Create a text representation of the image
    char *text = malloc((WIDTH + 1) * HEIGHT);
    if (!text) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            text[j * (WIDTH + 1) + i] = ".:-=+*#%@";
            text[j * (WIDTH + 1) + i] = (char)round(magnitude[j * WIDTH + i] / 255.0 * 7);
        }
        text[j * (WIDTH + 1) + WIDTH] = '\n';
    }

    // Write the text representation of the image to the output file
    fwrite(text, 1, (WIDTH + 1) * HEIGHT, outfile);
    fclose(outfile);

    // Clean up
    free(image);
    free(magnitude);
    free(text);
    fftw_destroy_plan(plan);
    fftw_cleanup();

    return EXIT_SUCCESS;
}