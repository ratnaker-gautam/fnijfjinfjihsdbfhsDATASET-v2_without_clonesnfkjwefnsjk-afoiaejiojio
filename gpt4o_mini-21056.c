//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

void draw_fractal() {
    // Sherlock's intricate investigation into the complex world
    printf("As Sherlock Holmes gazed at the mysterious fractal,\n");
    printf("he pondered the depths of complexity that lie beneath the surface.\n");
    printf("Let us unveil this enigma...\n\n");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Translate pixel position to a point in the complex plane
            double a = (double)x / WIDTH * 4.0 - 2.0; // Real part
            double b = (double)y / HEIGHT * 4.0 - 2.0; // Imaginary part
            complex double c = a + b * I;
            complex double z = 0.0 + 0.0 * I;
            int n;

            // Iterate to determine the color/character to display
            for (n = 0; n < MAX_ITER && cabs(z) < 2.0; n++) {
                z = z * z + c;
            }

            // Choose a character based on the number of iterations
            if (n == MAX_ITER) {
                putchar('#'); // Part of the fractal
            } else {
                putchar(' '); // Background
            }
        }
        putchar('\n');
    }

    printf("\nAnd thus, the complexity unfurls, much like the layers of a mystery.\n");
    printf("Only the most astute, such as Holmes himself, can appreciate the beauty that lies within.\n");
}

int main() {
    // A curious journey into the heart of fractals
    printf("A Fractal Investigation by Sherlock Holmes\n");
    printf("=========================================\n");
    
    // Generate the fractal
    draw_fractal();

    // End of Holmes's silent contemplation
    printf("\nThe case of the fractal remains an eternal puzzle in the complex realm of mathematics.\n");
    return 0;
}