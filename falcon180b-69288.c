//Falcon-180B DATASET v1.0 Category: Error handling ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the function to calculate the volume of a sphere
double calculate_sphere_volume(double radius) {
    return (4.0 / 3.0) * PI * pow(radius, 3);
}

// Define the function to calculate the surface area of a sphere
double calculate_sphere_surface_area(double radius) {
    return 4 * PI * pow(radius, 2);
}

// Define the function to calculate the diameter of a sphere
double calculate_sphere_diameter(double radius) {
    return 2 * radius;
}

// Define the function to calculate the circumference of a sphere
double calculate_sphere_circumference(double radius) {
    return 2 * PI * radius;
}

// Define the main function
int main() {
    double radius;

    // Prompt the user to enter the radius of the sphere
    printf("Enter the radius of the sphere: ");
    if (scanf("%lf", &radius)!= 1) {
        printf("Error: Invalid input. Please enter a valid number.\n");
        return 1;
    }

    // Calculate the volume of the sphere
    double volume = calculate_sphere_volume(radius);

    // Calculate the surface area of the sphere
    double surface_area = calculate_sphere_surface_area(radius);

    // Calculate the diameter of the sphere
    double diameter = calculate_sphere_diameter(radius);

    // Calculate the circumference of the sphere
    double circumference = calculate_sphere_circumference(radius);

    // Print the results
    printf("The volume of the sphere is: %.2lf\n", volume);
    printf("The surface area of the sphere is: %.2lf\n", surface_area);
    printf("The diameter of the sphere is: %.2lf\n", diameter);
    printf("The circumference of the sphere is: %.2lf\n", circumference);

    return 0;
}