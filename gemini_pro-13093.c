//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: funny
#include <stdio.h>
#include <math.h>

// Calculate the area of a triangle using Heron's formula
double triangle_area(double a, double b, double c) {
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

// Calculate the circumference of a circle
double circle_circumference(double radius) {
    return 2 * M_PI * radius;
}

// Calculate the volume of a sphere
double sphere_volume(double radius) {
    return (4 / 3) * M_PI * pow(radius, 3);
}

int main() {
    // Declare some variables to store the geometric shapes and their dimensions
    double triangle_a, triangle_b, triangle_c;
    double circle_radius;
    double sphere_radius;

    // Prompt the user to enter the dimensions of the triangle
    printf("Enter the lengths of the three sides of the triangle, separated by spaces: ");
    scanf("%lf %lf %lf", &triangle_a, &triangle_b, &triangle_c);

    // Calculate and print the area of the triangle
    double triangle_area_result = triangle_area(triangle_a, triangle_b, triangle_c);
    printf("The area of the triangle is: %lf\n", triangle_area_result);

    // Prompt the user to enter the radius of the circle
    printf("Enter the radius of the circle: ");
    scanf("%lf", &circle_radius);

    // Calculate and print the circumference of the circle
    double circle_circumference_result = circle_circumference(circle_radius);
    printf("The circumference of the circle is: %lf\n", circle_circumference_result);

    // Prompt the user to enter the radius of the sphere
    printf("Enter the radius of the sphere: ");
    scanf("%lf", &sphere_radius);

    // Calculate and print the volume of the sphere
    double sphere_volume_result = sphere_volume(sphere_radius);
    printf("The volume of the sphere is: %lf\n", sphere_volume_result);

    return 0;
}