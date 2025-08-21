//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: active
#include <stdio.h>
#include <math.h>

// Function to calculate the area of a triangle given its base and height
double triangle_area(double base, double height) {
    return 0.5 * base * height;
}

// Function to calculate the volume of a cube given its side length
double cube_volume(double side_length) {
    return pow(side_length, 3);
}

// Function to calculate the surface area of a sphere given its radius
double sphere_surface_area(double radius) {
    return 4 * M_PI * pow(radius, 2);
}

// Function to calculate the circumference of a circle given its radius
double circle_circumference(double radius) {
    return 2 * M_PI * radius;
}

// Function to calculate the hypotenuse of a right triangle given its two other sides
double right_triangle_hypotenuse(double side1, double side2) {
    return sqrt(pow(side1, 2) + pow(side2, 2));
}

// Function to calculate the discriminant of a quadratic equation given its coefficients
double quadratic_discriminant(double a, double b, double c) {
    return pow(b, 2) - 4 * a * c;
}

// Function to calculate the roots of a quadratic equation given its coefficients
void quadratic_roots(double a, double b, double c, double roots[2]) {
    double discriminant = quadratic_discriminant(a, b, c);
    if (discriminant < 0) {
        // No real roots
        roots[0] = NAN;
        roots[1] = NAN;
    } else {
        // Two real roots
        roots[0] = (-b + sqrt(discriminant)) / (2 * a);
        roots[1] = (-b - sqrt(discriminant)) / (2 * a);
    }
}

int main() {
    // Example usage of the math functions

    // Calculate the area of a triangle with base 5 and height 7
    double triangle_area_result = triangle_area(5, 7);
    printf("Triangle area: %.2f\n", triangle_area_result);

    // Calculate the volume of a cube with side length 3
    double cube_volume_result = cube_volume(3);
    printf("Cube volume: %.2f\n", cube_volume_result);

    // Calculate the surface area of a sphere with radius 4
    double sphere_surface_area_result = sphere_surface_area(4);
    printf("Sphere surface area: %.2f\n", sphere_surface_area_result);

    // Calculate the circumference of a circle with radius 5
    double circle_circumference_result = circle_circumference(5);
    printf("Circle circumference: %.2f\n", circle_circumference_result);

    // Calculate the hypotenuse of a right triangle with sides 3 and 4
    double right_triangle_hypotenuse_result = right_triangle_hypotenuse(3, 4);
    printf("Right triangle hypotenuse: %.2f\n", right_triangle_hypotenuse_result);

    // Calculate the discriminant of a quadratic equation with coefficients 1, -2, and 3
    double quadratic_discriminant_result = quadratic_discriminant(1, -2, 3);
    printf("Quadratic discriminant: %.2f\n", quadratic_discriminant_result);

    // Calculate the roots of a quadratic equation with coefficients 1, -2, and 3
    double roots[2];
    quadratic_roots(1, -2, 3, roots);
    printf("Quadratic roots: %.2f, %.2f\n", roots[0], roots[1]);

    return 0;
}