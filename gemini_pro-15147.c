//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Variable declarations
    int a, b, c;
    float x, y, z;
    double d, e, f;
    long double g, h, i;
    
    // Integer operations
    a = 10;
    b = 20;
    c = a + b;
    printf("Integer addition: %d\n", c);
    
    // Floating-point operations
    x = 10.5;
    y = 20.7;
    z = x + y;
    printf("Floating-point addition: %f\n", z);
    
    // Double-precision operations
    d = 10.5e-10;
    e = 20.7e-10;
    f = d + e;
    printf("Double-precision addition: %f\n", f);
    
    // Long double operations
    g = 10.5e-20;
    h = 20.7e-20;
    i = g + h;
    printf("Long double addition: %Lf\n", i);
    
    // Mixed operations
    a = 10;
    x = 10.5;
    y = a + x;
    printf("Mixed addition: %f\n", y);
    
    // Trigonometric functions
    x = 30.0;
    y = sin(x * M_PI / 180.0);
    printf("Sine of 30 degrees: %f\n", y);
    
    // Logarithmic functions
    x = 10.0;
    y = log(x);
    printf("Natural logarithm of 10: %f\n", y);
    
    // Power functions
    x = 2.0;
    y = pow(x, 3.0);
    printf("2 to the power of 3: %f\n", y);
    
    // Absolute value function
    x = -10.0;
    y = fabs(x);
    printf("Absolute value of -10: %f\n", y);
    
    // Rounding functions
    x = 10.5;
    y = round(x);
    printf("Rounded value of 10.5: %f\n", y);
    
    // Ceiling and floor functions
    x = 10.5;
    y = ceil(x);
    z = floor(x);
    printf("Ceiling of 10.5: %f\nFloor of 10.5: %f\n", y, z);
    
    // Random number generation
    srand(time(NULL));
    x = rand() / (RAND_MAX + 1.0);
    printf("Random number between 0 and 1: %f\n", x);
    
    return 0;
}