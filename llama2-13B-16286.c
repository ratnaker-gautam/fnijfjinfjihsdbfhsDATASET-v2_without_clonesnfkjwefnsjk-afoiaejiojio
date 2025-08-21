//LLAMA2-13B DATASET v1.0 Category: Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int x, y, z, w;
    float a, b, c, d, e, f;
    char o;

    // Calculate the area of a circle
    printf("Enter the radius of the circle: ");
    scanf("%f", &a);
    b = 3.14159 * a * a;
    printf("The area of the circle is: %f\n", b);

    // Calculate the volume of a sphere
    printf("Enter the radius of the sphere: ");
    scanf("%f", &b);
    c = (4.0 / 3.0) * pow(b, 3.0);
    printf("The volume of the sphere is: %f\n", c);

    // Calculate the surface area of a sphere
    printf("Enter the radius of the sphere: ");
    scanf("%f", &b);
    d = 2 * M_PI * b * b;
    e = d * b;
    printf("The surface area of the sphere is: %f\n", e);

    // Calculate the length of a hypotenuse
    printf("Enter two sides of a right triangle: ");
    scanf("%d%d", &x, &y);
    z = sqrt(x * x + y * y);
    printf("The length of the hypotenuse is: %d\n", z);

    // Calculate the value of Euler's number
    printf("Enter a positive integer: ");
    scanf("%d", &w);
    f = factorial(w);
    printf("Euler's number is: %f\n", f);

    // Calculate the value of pi
    printf("Enter the radius of a circle: ");
    scanf("%f", &a);
    o = (int) (a * M_PI);
    printf("pi is: %c\n", o);

    return 0;
}

int factorial(int n) {
    int i, result = 1;

    for (i = 1; i <= n; i++) {
        result *= i;
    }

    return result;
}