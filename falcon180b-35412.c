//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

typedef struct {
    double x, y;
} Point;

void fractal(double x, double y, int iterations) {
    if (iterations == 0) {
        return;
    }
    
    double real = 0.0;
    double imag = 0.0;
    
    for (int i = 0; i < iterations; i++) {
        double zx = x * x - y * y + 0.1;
        double zy = 2.0 * x * y + 0.1;
        x = zx;
        y = zy;
        
        if (x * x + y * y > 4.0) {
            real += (iterations - i) / iterations;
            break;
        }
    }
    
    if (real > 0.0) {
        fprintf(stdout, "%d ", iterations);
    }
}

int main() {
    int x, y;
    int max_x = WIDTH - 1;
    int max_y = HEIGHT - 1;
    
    for (y = 0; y <= max_y; y++) {
        for (x = 0; x <= max_x; x++) {
            double real = (double)x / WIDTH * 3.0 - 2.0;
            double imag = (double)y / HEIGHT * 2.0 - 1.0;
            
            int iterations = 0;
            fractal(real, imag, iterations);
        }
    }
    
    return 0;
}