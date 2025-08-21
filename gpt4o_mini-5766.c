//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <errno.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    unsigned char r, g, b;
} Color;

void saveImage(const char *filename, unsigned char *img) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        perror("Error opening file for writing");
        return;
    }
    fprintf(f, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(img, 1, WIDTH * HEIGHT * 3, f);
    fclose(f);
}

Color fractalColor(int iteration) {
    Color c;
    if (iteration == MAX_ITER) {
        c.r = 0;
        c.g = 0;
        c.b = 0;
    } else {
        c.r = (iteration % 256);
        c.g = (iteration * 5 % 256);
        c.b = (iteration * 10 % 256);
    }
    return c;
}

void generateFractal(unsigned char *img) {
    double minRe = -2.0, maxRe = 1.0;
    double minIm = -1.5, maxIm = 1.5;
    double re_factor = (maxRe - minRe) / (WIDTH - 1);
    double im_factor = (maxIm - minIm) / (HEIGHT - 1);

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double c_re = minRe + x * re_factor;
            double c_im = minIm + y * im_factor;
            double z_re = c_re, z_im = c_im;
            int iteration = 0;

            while (z_re * z_re + z_im * z_im < 4 && iteration < MAX_ITER) {
                double z_re_temp = z_re * z_re - z_im * z_im + c_re;
                z_im = 2 * z_re * z_im + c_im;
                z_re = z_re_temp;
                iteration++;
            }

            Color color = fractalColor(iteration);
            int pixelIndex = (x + y * WIDTH) * 3;
            img[pixelIndex] = color.r;
            img[pixelIndex + 1] = color.g;
            img[pixelIndex + 2] = color.b;
        }
    }
}

void printPostApocalypticMessage() {
    printf("In the remnants of a world lost, we seek beauty in chaos...\n");
    printf("As the sun sets behind crumbling walls, we find solace in fractals...\n");
    printf("Each pixel, a story of rebirth, echoes of colors dancing in the void...\n");
}

int main() {
    unsigned char *img = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (img == NULL) {
        perror("Error allocating memory for image");
        return EXIT_FAILURE;
    }

    printPostApocalypticMessage();
    generateFractal(img);
    saveImage("post_apocalyptic_fractal.ppm", img);
    
    free(img);
    printf("Fractal image generated: post_apocalyptic_fractal.ppm\n");
    return EXIT_SUCCESS;
}