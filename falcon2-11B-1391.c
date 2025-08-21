//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_ITERATIONS 1000
#define WIDTH 800
#define HEIGHT 600
#define FRAME_BUFFER_SIZE (WIDTH*HEIGHT*4)

int main(int argc, char** argv) {
    // Check command line arguments
    if (argc!= 2) {
        printf("Usage: mandelbrot <output file>\n");
        return 1;
    }

    // Create a frame buffer to hold the image
    unsigned char* frameBuffer = (unsigned char*)malloc(FRAME_BUFFER_SIZE);
    if (frameBuffer == NULL) {
        printf("Failed to allocate frame buffer memory\n");
        return 1;
    }

    // Generate the Mandelbrot set
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int x = (double)i / (double)(WIDTH-1);
            int y = (double)j / (double)(HEIGHT-1);
            int c = 0.0;
            int max_iterations = MAX_ITERATIONS;
            int iteration = 0;
            while (c * c < 4.0 && iteration < max_iterations) {
                c = c * c - x - y * 1.0;
                iteration++;
            }
            frameBuffer[(i * WIDTH + j) * 4 + 0] = (unsigned char)((iteration < max_iterations)? 255 : 0);
            frameBuffer[(i * WIDTH + j) * 4 + 1] = (unsigned char)((iteration < max_iterations)? 255 : 0);
            frameBuffer[(i * WIDTH + j) * 4 + 2] = (unsigned char)((iteration < max_iterations)? 255 : 0);
            frameBuffer[(i * WIDTH + j) * 4 + 3] = (unsigned char)((iteration < max_iterations)? 255 : 0);
        }
    }

    // Save the image as a PNG file
    FILE* fp = fopen(argv[1], "wb");
    if (fp == NULL) {
        printf("Failed to open output file\n");
        return 1;
    }
    fwrite(frameBuffer, 1, FRAME_BUFFER_SIZE, fp);
    fclose(fp);

    // Free the frame buffer
    free(frameBuffer);

    return 0;
}