//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Variables
    double x, y, z, w;
    int i, j, k;
    char c;
    
    // Input
    printf("Enter a value for x: ");
    scanf("%lf", &x);
    printf("Enter a value for y: ");
    scanf("%lf", &y);
    printf("Enter a value for z: ");
    scanf("%lf", &z);
    printf("Enter a value for w: ");
    scanf("%lf", &w);
    printf("Enter a value for i: ");
    scanf("%d", &i);
    printf("Enter a value for j: ");
    scanf("%d", &j);
    printf("Enter a value for k: ");
    scanf("%d", &k);
    printf("Enter a character: ");
    scanf(" %c", &c);
    
    // Calculations
    x = pow(x, 2) + y * z;
    y = exp(w) - cos(z);
    z = log(i) + j * k;
    w = sin(x) + tan(y);
    i = abs(i - j) + k;
    j = ceil(j / k) - floor(i / j);
    k = round(k / i) + trunc(j / k);
    c = toupper(c);
    
    // Output
    printf("x = %.2f\n", x);
    printf("y = %.2f\n", y);
    printf("z = %.2f\n", z);
    printf("w = %.2f\n", w);
    printf("i = %d\n", i);
    printf("j = %d\n", j);
    printf("k = %d\n", k);
    printf("c = %c\n", c);
    
    return 0;
}