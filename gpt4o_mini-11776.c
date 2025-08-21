//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TERMS 20
#define SPACING_FACTOR 5
#define ANGLE_INCREMENT 0.125

void draw_spiral(int fib[], int n) {
    double angle = 0.0; 
    int x = 0, y = 0; 
    for (int i = 1; i < n; i++) {
        angle += ANGLE_INCREMENT;
        x = (int)(fib[i] * cos(angle) * SPACING_FACTOR);
        y = (int)(fib[i] * sin(angle) * SPACING_FACTOR);

        // Draw the Fibonacci line segment
        for (int j = 0; j < fib[i]; j++) {
            printf("\033[%d;%dH*", y + (MAX_TERMS / 2), x + (MAX_TERMS / 2));
        }
    }
}

void generate_fibonacci(int n, int fib[]) {
    if (n < 1) return;
    fib[0] = 0; 
    if (n < 2) return;
    fib[1] = 1; 
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2]; 
    }
}

int main() {
    int fib[MAX_TERMS]; 
    printf("Generating Fibonacci Sequence:\n");
    generate_fibonacci(MAX_TERMS, fib);
    
    for (int i = 0; i < MAX_TERMS; i++) {
        printf("Fibonacci[%d]: %d\n", i, fib[i]);
    }

    printf("\nVisualizing Fibonacci Sequence as a Spiral:\n");
    draw_spiral(fib, MAX_TERMS);
    
    // Resetting terminal colors and moving cursor to a safe position
    printf("\033[0m\033[%d;%dH", MAX_TERMS + 2, 0);
    
    // Ensure the output stays visible
    printf("Press Enter to exit...");
    getchar();  // Wait for user's input before exiting

    return 0;
}