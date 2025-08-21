//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

int main() {
    float x, y, z, w;

    // Exercise 1: Evaluate the expression sin(x) + cos(x) for x = 0, π/2, π, 3π/2, 2π
    x = 0;
    y = sin(x) + cos(x);
    printf("%f\n", y);

    x = M_PI/2;
    y = sin(x) + cos(x);
    printf("%f\n", y);

    x = M_PI;
    y = sin(x) + cos(x);
    printf("%f\n", y);

    x = M_PI/2;
    y = sin(x) + cos(x);
    printf("%f\n", y);

    x = 2*M_PI;
    y = sin(x) + cos(x);
    printf("%f\n", y);

    // Exercise 2: Evaluate the expression sin(x) - cos(x) for x = 0, π/2, π, 3π/2, 2π
    x = 0;
    y = sin(x) - cos(x);
    printf("%f\n", y);

    x = M_PI/2;
    y = sin(x) - cos(x);
    printf("%f\n", y);

    x = M_PI;
    y = sin(x) - cos(x);
    printf("%f\n", y);

    x = M_PI/2;
    y = sin(x) - cos(x);
    printf("%f\n", y);

    x = 2*M_PI;
    y = sin(x) - cos(x);
    printf("%f\n", y);

    // Exercise 3: Evaluate the expression tan(x) for x = 0, π/4, π/2, 3π/4, π
    x = 0;
    y = tan(x);
    printf("%f\n", y);

    x = M_PI/4;
    y = tan(x);
    printf("%f\n", y);

    x = M_PI/2;
    y = tan(x);
    printf("%f\n", y);

    x = 3*M_PI/4;
    y = tan(x);
    printf("%f\n", y);

    x = M_PI;
    y = tan(x);
    printf("%f\n", y);

    return 0;
}