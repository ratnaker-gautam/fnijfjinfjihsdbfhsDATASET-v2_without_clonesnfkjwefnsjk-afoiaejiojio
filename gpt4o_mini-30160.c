//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Define the width and height of the ASCII art output
#define WIDTH 80
#define HEIGHT 40

// Function to calculate the Mandelbrot set
void mandelbrot() {
    int x, y;
    double realMin = -2.0, realMax = 1.0;
    double imagMin = -1.5, imagMax = 1.5;
    double realFactor = (realMax - realMin) / (WIDTH - 1);
    double imagFactor = (imagMax - imagMin) / (HEIGHT - 1);
    
    // Loop over each point in the complex plane
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            double realPart = realMin + x * realFactor;
            double imagPart = imagMin + y * imagFactor;
            double originalReal = realPart;
            double originalImag = imagPart;

            int iteration;
            int maxIteration = 100;
            for (iteration = 0; iteration < maxIteration; iteration++) {
                double realSquared = realPart * realPart;
                double imagSquared = imagPart * imagPart;
                if (realSquared + imagSquared > 4.0) {
                    break;
                }
                imagPart = 2.0 * realPart * imagPart + originalImag;
                realPart = realSquared - imagSquared + originalReal;
            }
            
            // Use characters to represent iterations
            if (iteration == maxIteration) {
                putchar('#'); // Inside the Mandelbrot set
            } else {
                putchar(' '); // Outside the Mandelbrot set
            }
        }
        putchar('\n'); // New line at the end of each row
    }
}

int main() {
    // Display the Mandelbrot fractal
    mandelbrot();
    
    return 0;
}