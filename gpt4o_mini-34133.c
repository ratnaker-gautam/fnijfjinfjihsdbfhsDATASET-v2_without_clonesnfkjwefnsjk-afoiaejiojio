//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

void draw_mandelbrot() {
    double min_real = -2.0;
    double max_real = 1.0;
    double min_imaginary = -1.0;
    double max_imaginary = 1.0;
    
    double real_factor = (max_real - min_real) / (WIDTH - 1);
    double imaginary_factor = (max_imaginary - min_imaginary) / (HEIGHT - 1);

    printf("\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real_part = min_real + x * real_factor;
            double imaginary_part = max_imaginary - y * imaginary_factor;
            double real_temp = real_part;
            double imaginary_temp = imaginary_part;
            int iter;

            for (iter = 0; iter < MAX_ITER; iter++) {
                double real_squared = real_temp * real_temp;
                double imaginary_squared = imaginary_temp * imaginary_temp;

                if (real_squared + imaginary_squared > 4.0) {
                    break;
                }

                imaginary_temp = 2 * real_temp * imaginary_temp + imaginary_part;
                real_temp = real_squared - imaginary_squared + real_part;
            }

            if (iter == MAX_ITER) {
                printf("#"); // Inside the Mandelbrot set
            } else {
                printf(" "); // Outside the Mandelbrot set
            }
        }
        printf("\n");
    }
}

int main() {
    printf("🌈 Welcome to the Happy Mandelbrot Fractal Generator! 🌈\n\n");
    draw_mandelbrot();
    printf("\n✨ Enjoy the beauty of mathematics! ✨\n");
    return 0;
}