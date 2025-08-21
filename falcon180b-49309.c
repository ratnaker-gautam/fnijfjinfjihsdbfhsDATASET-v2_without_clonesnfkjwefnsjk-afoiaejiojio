//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: scientific
#include <stdio.h>
#include <math.h>

// Function to calculate the area of a circle
double circle_area(double radius) {
    return M_PI * pow(radius, 2);
}

// Function to calculate the volume of a sphere
double sphere_volume(double radius) {
    return (4.0 / 3.0) * M_PI * pow(radius, 3);
}

// Function to calculate the surface area of a sphere
double sphere_surface_area(double radius) {
    return 4 * M_PI * pow(radius, 2);
}

// Function to calculate the perimeter of a square
double square_perimeter(double side) {
    return 4 * side;
}

// Function to calculate the area of a square
double square_area(double side) {
    return pow(side, 2);
}

// Function to calculate the perimeter of a rectangle
double rectangle_perimeter(double length, double width) {
    return 2 * (length + width);
}

// Function to calculate the area of a rectangle
double rectangle_area(double length, double width) {
    return length * width;
}

int main() {
    double radius, side, length, width;

    // Prompt user for input
    printf("Enter the radius of a circle: ");
    scanf("%lf", &radius);
    printf("The area of the circle is %lf\n", circle_area(radius));
    printf("The volume of the sphere is %lf\n", sphere_volume(radius));
    printf("The surface area of the sphere is %lf\n", sphere_surface_area(radius));

    // Prompt user for input
    printf("Enter the side length of a square: ");
    scanf("%lf", &side);
    printf("The perimeter of the square is %lf\n", square_perimeter(side));
    printf("The area of the square is %lf\n", square_area(side));

    // Prompt user for input
    printf("Enter the length and width of a rectangle: ");
    scanf("%lf %lf", &length, &width);
    printf("The perimeter of the rectangle is %lf\n", rectangle_perimeter(length, width));
    printf("The area of the rectangle is %lf\n", rectangle_area(length, width));

    return 0;
}