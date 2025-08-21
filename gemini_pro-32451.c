//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: satisfied
#include <stdio.h>
#include <math.h>

// Function to calculate the area of a triangle
double triangle_area(double base, double height) {
    return 0.5 * base * height;
}

// Function to calculate the circumference of a circle
double circle_circumference(double radius) {
    return 2 * M_PI * radius;
}

// Function to calculate the volume of a sphere
double sphere_volume(double radius) {
    return (4 / 3) * M_PI * pow(radius, 3);
}

// Function to calculate the surface area of a cube
double cube_surface_area(double side_length) {
    return 6 * pow(side_length, 2);
}

// Function to calculate the volume of a cube
double cube_volume(double side_length) {
    return pow(side_length, 3);
}

// Function to calculate the surface area of a cylinder
double cylinder_surface_area(double radius, double height) {
    return 2 * M_PI * radius * (radius + height);
}

// Function to calculate the volume of a cylinder
double cylinder_volume(double radius, double height) {
    return M_PI * pow(radius, 2) * height;
}

// Function to calculate the surface area of a cone
double cone_surface_area(double radius, double height) {
    return M_PI * radius * (radius + sqrt(pow(radius, 2) + pow(height, 2)));
}

// Function to calculate the volume of a cone
double cone_volume(double radius, double height) {
    return (1 / 3) * M_PI * pow(radius, 2) * height;
}

int main() {
    // Define some variables
    double base = 10.0;
    double height = 5.0;
    double radius = 3.0;
    double side_length = 4.0;

    // Calculate the area of a triangle
    double triangle_area_result = triangle_area(base, height);
    printf("Triangle area: %.2f\n", triangle_area_result);

    // Calculate the circumference of a circle
    double circle_circumference_result = circle_circumference(radius);
    printf("Circle circumference: %.2f\n", circle_circumference_result);

    // Calculate the volume of a sphere
    double sphere_volume_result = sphere_volume(radius);
    printf("Sphere volume: %.2f\n", sphere_volume_result);

    // Calculate the surface area of a cube
    double cube_surface_area_result = cube_surface_area(side_length);
    printf("Cube surface area: %.2f\n", cube_surface_area_result);

    // Calculate the volume of a cube
    double cube_volume_result = cube_volume(side_length);
    printf("Cube volume: %.2f\n", cube_volume_result);

    // Calculate the surface area of a cylinder
    double cylinder_surface_area_result = cylinder_surface_area(radius, height);
    printf("Cylinder surface area: %.2f\n", cylinder_surface_area_result);

    // Calculate the volume of a cylinder
    double cylinder_volume_result = cylinder_volume(radius, height);
    printf("Cylinder volume: %.2f\n", cylinder_volume_result);

    // Calculate the surface area of a cone
    double cone_surface_area_result = cone_surface_area(radius, height);
    printf("Cone surface area: %.2f\n", cone_surface_area_result);

    // Calculate the volume of a cone
    double cone_volume_result = cone_volume(radius, height);
    printf("Cone volume: %.2f\n", cone_volume_result);

    return 0;
}