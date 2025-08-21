//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: innovative
#include <stdio.h>
#include <complex.h>
#include <unistd.h>

// Dimensions of the fractal
#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

// Character set to represent the number of iterations
const char *chars = "@%#*+=-:. ";

void generate_mandelbrot() {
    // Variables to hold complex numbers
    double complex c, z;
    int iter;
    double real_min = -2.0, real_max = 1.0;
    double imag_min = -1.0, imag_max = 1.0;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Translate pixel position to a complex number
            double real = real_min + (real_max - real_min) * x / (WIDTH - 1);
            double imag = imag_min + (imag_max - imag_min) * y / (HEIGHT - 1);
            c = real + imag * I;
            z = 0;

            // Iterate to check if the point is in the Mandelbrot set
            iter = 0;
            while (cabs(z) <= 2.0 && iter < MAX_ITER) {
                z = z * z + c;
                iter++;
            }

            // Map the number of iterations to the corresponding character
            if (iter == MAX_ITER) {
                printf("#"); // Inside the set
            } else {
                int char_index = (iter * (sizeof(chars) - 1)) / MAX_ITER;
                printf("%c", chars[char_index]);
            }
        }
        printf("\n");
    }
}

int main() {
    // Set terminal characteristics for smoother ASCII art
    printf("\033[2J\033[H"); // Clear the screen
    printf("Mandelbrot Fractal:\n\n");
    generate_mandelbrot(); // Generate and display the fractal
    return 0;
}