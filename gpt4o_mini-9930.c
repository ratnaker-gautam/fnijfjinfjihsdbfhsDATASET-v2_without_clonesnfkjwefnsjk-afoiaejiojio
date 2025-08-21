//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void drawFractal(unsigned char *image, int width, int height) {
    double x0, y0, x, y, xtemp;
    int i;

    for (int px = 0; px < width; px++) {
        for (int py = 0; py < height; py++) {
            x0 = (px - width / 2) * 4.0 / width;
            y0 = (py - height / 2) * 4.0 / height;
            x = 0;
            y = 0;

            i = 0;
            while (x * x + y * y < 4 && i < MAX_ITER) {
                xtemp = x * x - y * y + x0;
                y = 2 * x * y + y0;
                x = xtemp;
                i++;
            }

            int r = (i % 256);
            int g = (i * 5) % 256;
            int b = (i * 10) % 256;

            if (i == MAX_ITER) {
                r = g = b = 0; // Black for points in the set
            }

            int pixel_index = (py * width + px) * 3;
            image[pixel_index + 0] = r; // Red
            image[pixel_index + 1] = g; // Green
            image[pixel_index + 2] = b; // Blue
        }
    }
}

void saveImage(const char *filename, unsigned char *image, int width, int height) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Error: cannot open file %s\n", filename);
        exit(1);
    }
    
    fprintf(f, "P6\n%d %d\n255\n", width, height);
    fwrite(image, 3, width * height, f);
    fclose(f);
}

int main() {
    unsigned char *image = malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Error: cannot allocate memory for image\n");
        return 1;
    }

    /* Drawing the fractal */
    drawFractal(image, WIDTH, HEIGHT);
    
    /* Saving the image */
    saveImage("fractal.ppm", image, WIDTH, HEIGHT);

    free(image);
    printf("Fractal generated and saved as 'fractal.ppm'\n");
    
    return 0;
}