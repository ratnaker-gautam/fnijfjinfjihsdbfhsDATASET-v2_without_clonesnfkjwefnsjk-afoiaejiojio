//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

// Function to map the pixel coordinates to the complex plane
void mandelbrot() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - (WIDTH / 2.0)) * 4.0 / WIDTH; // Map to real part
            double imag = (y - (HEIGHT / 2.0)) * 4.0 / HEIGHT; // Map to imaginary part
            
            int iter;
            double z_real = 0.0;
            double z_imag = 0.0;
            
            // Compute the Mandelbrot iterations
            for (iter = 0; iter < MAX_ITER; iter++) {
                double z_real2 = z_real * z_real;
                double z_imag2 = z_imag * z_imag;
                
                if (z_real2 + z_imag2 > 4.0) { // Check if in Mandelbrot set
                    break;
                }
                
                z_imag = 2 * z_real * z_imag + imag; // Update imaginary part
                z_real = z_real2 - z_imag2 + real;  // Update real part
            }
            
            // Map iteration count to character for visualization
            if (iter == MAX_ITER) {
                printf("#"); // Inside the Mandelbrot set
            } else {
                char c = ' ';
                switch (iter % 8) {
                    case 0: c = '.'; break;
                    case 1: c = '*'; break;
                    case 2: c = '+'; break;
                    case 3: c = 'x'; break;
                    case 4: c = 'o'; break;
                    case 5: c = '8'; break;
                    case 6: c = '%'; break;
                    case 7: c = '#'; break;
                }
                printf("%c", c); // Character for different iteration counts
            }
        }
        printf("\n"); // New line after finishing a row
    }
}

int main() {
    printf("Generating the Mandelbrot set...\n");
    mandelbrot(); // Call the function to generate the Mandelbrot set
    return 0; // Return success
}

// Compile and run the program using:
// gcc mandelbrot.c -o mandelbrot -lm
// ./mandelbrot