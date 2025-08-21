//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <complex.h>

#define WIDTH 1024
#define HEIGHT 1024
#define MAX_ITER 100

int main() {
    //Seed the random number generator
    srand(time(NULL));

    //Create the image buffer
    unsigned char *image = malloc(WIDTH * HEIGHT * 3);

    //For each pixel in the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            //Convert the pixel coordinates to complex coordinates
            double cx = (double)x / WIDTH * 4 - 2;
            double cy = (double)y / HEIGHT * 4 - 2;

            //Initialize the complex number
            double complex c = cx + cy * I;

            //Initialize the iteration count
            int iter = 0;

            //While the complex number is not in the Mandelbrot set
            while (cabs(c) < 2 && iter < MAX_ITER) {
                //Square the complex number and add the constant
                c = c * c + c;

                //Increment the iteration count
                iter++;
            }

            //Set the pixel color based on the iteration count
            if (iter == MAX_ITER) {
                //The pixel is in the Mandelbrot set
                image[y * WIDTH * 3 + x * 3 + 0] = 0;
                image[y * WIDTH * 3 + x * 3 + 1] = 0;
                image[y * WIDTH * 3 + x * 3 + 2] = 0;
            } else {
                //The pixel is not in the Mandelbrot set
                image[y * WIDTH * 3 + x * 3 + 0] = (unsigned char)(iter * 255 / MAX_ITER);
                image[y * WIDTH * 3 + x * 3 + 1] = (unsigned char)(iter * 255 / MAX_ITER);
                image[y * WIDTH * 3 + x * 3 + 2] = (unsigned char)(iter * 255 / MAX_ITER);
            }
        }
    }

    //Write the image to a file
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    //Free the image buffer
    free(image);

    return 0;
}