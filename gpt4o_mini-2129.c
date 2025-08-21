//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

// Function to map pixel position to complex number
void map_to_complex(double real_min, double real_max, double imag_min, double imag_max, int x, int y, double* real, double* imag) {
    *real = real_min + (real_max - real_min) * x / WIDTH;
    *imag = imag_min + (imag_max - imag_min) * y / HEIGHT;
}

// Function to calculate Mandelbrot set
int mandelbrot(double real, double imag) {
    double z_real = 0.0, z_imag = 0.0;
    int iteration = 0;

    while (z_real * z_real + z_imag * z_imag <= 4.0 && iteration < MAX_ITER) {
        double temp_real = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2 * z_real * z_imag + imag;
        z_real = temp_real;
        iteration++;
    }
    return iteration;
}

// Function to write the image to a PPM file
void write_ppm(const char* filename, unsigned char* image) {
    FILE* fp = fopen(filename, "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT * 3, fp);
    fclose(fp);
}

// Function to generate the Mandelbrot fractal image
void generate_fractal(const char* filename) {
    unsigned char image[WIDTH * HEIGHT * 3];
    double real_min = -2.0, real_max = 1.0;
    double imag_min = -1.5, imag_max = 1.5;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real, imag;
            map_to_complex(real_min, real_max, imag_min, imag_max, x, y, &real, &imag);

            int iteration = mandelbrot(real, imag);
            int color = (iteration == MAX_ITER) ? 0 : (255 * iteration / MAX_ITER);

            image[(y * WIDTH + x) * 3 + 0] = color; // Red
            image[(y * WIDTH + x) * 3 + 1] = color; // Green
            image[(y * WIDTH + x) * 3 + 2] = color; // Blue
        }
    }

    write_ppm(filename, image);
}

int main(int argc, char* argv[]) {
    const char* filename = "mandelbrot.ppm";

    // Generate fractal and save to file
    generate_fractal(filename);
    
    // Notify user of completion
    printf("Mandelbrot fractal generated and saved to %s\n", filename);
    
    return 0;
}